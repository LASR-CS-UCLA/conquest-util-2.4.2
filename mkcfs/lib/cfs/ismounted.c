#include <errno.h>
#include <fcntl.h>
#include <mntent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

/* TODO figure out why the header files don't work */
extern int readlink(const char *path, char *buf, size_t bufsiz);
extern int lstat(const char *file, struct stat *buf);
#define S_ISLNK(mode)	 __S_ISTYPE((mode), __S_IFLNK)

#include "cfs.h"
#include "et/com_err.h"

errcode_t conquest_check_if_mounted(char *file, int *mount_flags) {
  FILE *f;
  struct mntent * mnt;
  int fd;
  struct stat buf;
  char symlink_content[255];
  char *device_name = file;

  /* TODO need to follow symlinks */
  if (lstat(file, &buf)) {
    fprintf(stderr, "Could not stat %s --- %s\n", file, error_message(errno));
    if (errno == ENOENT) {
      fprintf(stderr, "\nThe device apparently does "
	      "not exist; did you specify it correctly?\n");
    }
    exit(1);
  }

  if (S_ISLNK(buf.st_mode)) {
    memset(symlink_content, 0, 255);
    if (readlink(file, symlink_content, buf.st_size) < 0) {
      fprintf(stderr, "Unable to resolve the symlinked device %s --- %s\n",
	      file, error_message(errno));
      exit(1);
    }
    device_name = symlink_content;
  }
  
  *mount_flags = 0;
  if ((f = setmntent(MOUNTED, "r")) == NULL)
    return errno;
  while ((mnt = getmntent(f)) != NULL) {
    if (strcmp(device_name, mnt->mnt_fsname) == 0) {
      break;
    }
    if (strcmp(device_name, (mnt->mnt_fsname + strlen("/dev/"))) == 0) {
      break;
    }
  }
  endmntent(f);
  if (mnt == 0) {
    return 0;
  }
  *mount_flags = CONQUEST_MF_MOUNTED;
  
  if (!strcmp(mnt->mnt_dir, "/")) {
    *mount_flags |= CONQUEST_MF_ISROOT;
    fd = open(MOUNTED, O_RDWR);
    if (fd < 0) {
      if (errno == EROFS)
	*mount_flags |= CONQUEST_MF_READONLY;
    } else
      close(fd);
  }
  return 0;
}
