#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bitops.h"
#include "conquest_fs.h"
#include "cfs.h"
#include "cfs_err.h"
#include "cfs_io.h"
#include "et/com_err.h"

errcode_t 
conquest_initialize(const char *ssd_device_name, io_manager *ssd_manager, 
		    const char *disk_device_name, io_manager *disk_manager,
		    int flags, conquest_super_block *param,
		    conquest_file_system **ret_fs) {
  errcode_t retval = CONQUEST_ET_NO_MEMORY;
  conquest_file_system *fs;
  conquest_super_block *super;
  char *buf = NULL;
  unsigned long bits_per_ssd_block;
  unsigned long n_bbmap_blocks; 
  int i, j;

  if (!param || (disk_device_name && !param->disk_block_count)) {
    return CONQUEST_ET_INVALID_ARGUMENT;
  }

  super = malloc(sizeof(conquest_super_block));
  if (!super) { return retval; }
  memset(super, 0, sizeof(conquest_super_block));
  super->magic = CONQUEST_SSD_SUPER_MAGIC;
  super->state = CONQUEST_VALID_FS;
  super->max_mnt_count = CONQUEST_DFL_MAX_MNT_COUNT;

  strcpy(super->ssd_device_name, ssd_device_name);
  super->ssd_block_size = param->ssd_block_size;

  if (disk_device_name) {
    strcpy(super->disk_device_name, disk_device_name);
    super->disk_free_block_count = super->disk_block_count 
      = param->disk_block_count;
    super->disk_block_size = param->disk_block_size;
  }

  fs = malloc(sizeof(conquest_file_system));
  if (!fs) { goto cleanup1; }
  memset(fs, 0, sizeof(conquest_file_system));

  fs->magic = CONQUEST_ET_MAGIC_CFS_FILESYS;
  fs->flags = flags | CONQUEST_FLAG_RW | conquest_native_flag();
  fs->super = super;

  if (disk_device_name) {
    fs->disk_device_name = malloc(strlen(disk_device_name) + 1);
    if (!fs->disk_device_name) {
      goto cleanup2;
    }
    strcpy(fs->disk_device_name, disk_device_name);

    buf = malloc(strlen(fs->disk_device_name) + 80);
    if (!buf) {
      goto cleanup3;
    }
    sprintf(buf, "block bitmap for %s", fs->disk_device_name);

    retval = conquest_alloc_block_bitmap(fs, buf, &fs->block_map);
    if (retval) {
      goto cleanup4;
    }
    /* the disk stores only the super block */
    conquest_mark_block_bitmap(fs->block_map, CONQUEST_SUPER_BLOCK);
    super->disk_free_block_count -= 1;

    bits_per_ssd_block = super->ssd_block_size*8;
    n_bbmap_blocks 
      = super->disk_block_count / bits_per_ssd_block 
      + !((super->disk_block_count % bits_per_ssd_block) == 0);

    for (i = 0, j = CONQUEST_SUPER_BLOCK + 1; 
	 i < n_bbmap_blocks; 
	 i++, j++) {
      conquest_mark_block_bitmap(fs->block_map, j);
    }
    super->disk_free_block_count -= n_bbmap_blocks;


    retval = disk_manager->open(disk_device_name, IO_FLAG_RW, &fs->disk);
    if (retval) {
      goto cleanup5;
    } 
  }

  retval = ssd_manager->open(ssd_device_name, IO_FLAG_RW, &fs->ssd);
  if (retval) {
    goto cleanup5;
  } 

  fs->flags |= CONQUEST_FLAG_DIRTY | CONQUEST_FLAG_BB_DIRTY | 
    CONQUEST_FLAG_CHANGED;
  fs->ssd->block_size = fs->super->ssd_block_size;

  if (disk_device_name) {
    fs->disk->block_size = fs->super->disk_block_size;
  }

  *ret_fs = fs;
  return 0;

 cleanup5:
  conquest_free_block_bitmap(&fs->block_map);

 cleanup4:
  if (buf) {
    free(buf);
  }
 cleanup3:
  if (fs->disk_device_name) {
    free(fs->disk_device_name);
  }

 cleanup2:
  free(fs);

 cleanup1:
  free(super);
  return retval;
}
