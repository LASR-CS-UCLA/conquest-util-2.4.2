/* 
 * Usage: mkcfs [options] ssd-device
 */

#include <ctype.h>
#include <errno.h>
#include <getopt.h>
#include <linux/kdev_t.h>
#include <linux/major.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "conquest_fs.h"
#include "cfs/cfs.h"
#include "cfs/cfs_io.h"
#include "cfs/cfs_err.h"
#include "et/com_err.h"

extern int putenv(const char *string);

#define PATH_SET "PATH=/sbin"

conquest_super_block param;
const char *program_name = "mkcfs";
char *ssd_device_name = NULL;

/* command line options */
char *disk_device_name = NULL;

static void usage() {
  fprintf(stderr, "Usage: %s [-b block-size] [-d disk-device] ssd-device\n", 
	  program_name);
  exit(1);
}

static void proceed_question(NOARGS) {
  fflush(stdout);
  fflush(stderr);
  printf("Proceed anyway? (y, n) ");
  if (toupper(getchar()) != 'Y') { exit(1); }
}

static void check_plausibility(const char *device_name) {
  int val;
  struct stat s;
	
  val = stat(device_name, &s);
  
  if(val == -1) {
    fprintf(stderr, "Could not stat %s --- %s\n",
	    device_name, error_message(errno));
    if (errno == ENOENT) {
      fprintf(stderr, "\nThe device apparently does "
	      "not exist; did you specify it correctly?\n");
    }
    exit(1);
  }

  if(!S_ISBLK(s.st_mode)) {
    printf("%s is not a block special device.\n", device_name);
    proceed_question();
    return;
  } else if ((MAJOR(s.st_rdev) == HD_MAJOR &&
	      MINOR(s.st_rdev) % 64 == 0) ||
	     (SCSI_BLK_MAJOR(MAJOR(s.st_rdev)) &&
	      MINOR(s.st_rdev) % 16 == 0)) {
    printf("%s is entire device, not just one partition!\n", 
	   device_name);
    proceed_question();
  }
}

static void check_mount(char *device_name) {
  errcode_t retval;
  int mount_flags;

  retval = conquest_check_if_mounted(device_name, &mount_flags);
  if (retval) {
    com_err("conquest_check_if_mount", retval,
	    "while determining whether %s is mounted.",
	    device_name);
    return;
  }
  if (!(mount_flags & CONQUEST_MF_MOUNTED))
    return;
  fprintf(stderr, "%s is mounted; ", device_name);

  /* TODO implement the force mount option */
  fprintf(stderr, "will not make a filesystem here!\n");
  exit(1);
}

/*
 * supposes to perform various sanity checks and fully initalize the
 * super block data structure
 */
static void parse(int argc, char *argv[]) {
  char * old_path = getenv("PATH");
  int c;
  errcode_t retval;
  blk_t	dev_size;  /* in blocks */
  struct stat ssd_stat, disk_stat;

  if (old_path) {
    char *new_path;
		
    new_path = malloc(sizeof(PATH_SET) + 1 + strlen(old_path));
    strcpy(new_path, PATH_SET);
    strcat(new_path, ":");
    strcat(new_path, old_path);
    putenv(new_path);
  } else {
    putenv(PATH_SET);
  }

  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
  initialize_conquest_error_table();
  memset(&param, 0, sizeof(conquest_super_block));
  param.ssd_block_size = CONQUEST_SUPER_SSD_BLOCK_SIZE;
  param.disk_block_size = CONQUEST_SUPER_DISK_BLOCK_SIZE; 

  if (argc && *argv) { program_name = *argv; }
  while ((c = getopt(argc, argv, "b:d:")) != EOF) {
    switch (c) {
      case 'b':
	fprintf(stderr, "%s:  block-size option not yet implemented\n", 
		program_name);
	break;
      case 'd':
	disk_device_name = optarg;
	printf("disk device:  %s\n", optarg);
	break;
      default:
	usage();
    }
  }

  if (optind == argc) { usage(); }
  ssd_device_name = argv[optind];
  printf("ssd device:  %s\n", ssd_device_name);
  optind++;

  if (optind < argc) { usage(); }

  /* if the disk option is on */
  check_plausibility(ssd_device_name);  
  check_mount(ssd_device_name);

  if (disk_device_name) {
    check_plausibility(disk_device_name);  
    check_mount(disk_device_name);

    retval = CONQUEST_ET_BAD_DEVICE_NAME;
    if (stat(ssd_device_name, &ssd_stat)) {
      com_err(program_name, retval, 
	      "while stating the device");
      exit(1);
    }

    if (stat(disk_device_name, &disk_stat)) {
      com_err(program_name, retval, 
	      "while stating the device");
      exit(1);
    }
    if (ssd_stat.st_rdev == disk_stat.st_rdev) {
      retval = CONQUEST_ET_SAME_DEVICE;
      com_err(program_name, retval, 
	      "while comparing the input devices");
      exit(1);
    }

    retval = conquest_get_device_size(disk_device_name,
				      param.disk_block_size,
				      &dev_size);
    printf("device size in %lu-kbyte blocks:  %d\n", 
	   param.disk_block_size/1024, dev_size);
    if (retval && (retval != CONQUEST_ET_UNIMPLEMENTED)) {
      com_err(program_name, retval,
	      "while trying to determine filesystem size");
      exit(1);
    }
    if (!param.disk_block_count) {
      if (retval == CONQUEST_ET_UNIMPLEMENTED) {
	com_err(program_name, 0,
		"Couldn't determine device size; you "
		"must specify\nthe size of the "
		"filesystem\n");
	exit(1);
      } else {
	param.disk_block_count = dev_size;
      }
    }
  }
  /* TODO not sure what it does, do it later
  set_fs_defaults(fs_type, param_ext2, blocksize, &inode_ratio);
  */
}

/*
 * So, the mkcfs does not do much.  It parses some arguments, and burn the
 * superblock and the block bitmap at block 0 and block 1 of the ssd device.
 * During the first mount, the conquest file system module will create the
 * root directory and lost+found.  It saves me some code at the user level.
 */
int main(int argc, char *argv[]) {
  errcode_t retval = 0;
  conquest_file_system *fs; 

  parse(argc, argv);

  /* Initialize the superblock.... */
  
  retval = conquest_initialize(ssd_device_name, ssd_io_manager,
			       disk_device_name, unix_io_manager, 
			       0, &param, &fs);
  if (retval) {
    com_err(ssd_device_name, retval, "while setting up superblock");
    exit(1);
  }

  /* TODO generate a UUID for it... */
  /* TODO Set the volume label... */

  /*
   * first mount will cause the creation of the root directory and the
   * lost+found.
   */
  retval = conquest_flush(fs);
  if (retval) {
    printf("\nWarning, had trouble writing out superblocks.");
  }

  conquest_close(fs);

  return 0;
}




