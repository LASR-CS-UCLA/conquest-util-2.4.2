#ifndef _CFS_H
#define _CFS_H

#include <sys/types.h>

#include "conquest_fs.h"
#include "cfs_io.h"
#include "et/com_err.h"

/*
 * Where the master copy of the superblock is located, and how big
 * superblocks are supposed to be.  We define SUPERBLOCK_SIZE because
 * the size of the superblock structure is not necessarily trustworthy
 * (some versions have the padding set up so that the superblock is
 * 1032 bytes long).
 */
#define SUPERBLOCK_SIZE 	4096

typedef __u32		blk_t;

typedef struct conquest_file_system_tag conquest_file_system;

typedef struct conquest_block_bitmap_tag {
  errcode_t	        magic;
  conquest_file_system *fs;
  __u32		        start;
  __u32                 end;
  char *	        description;
  char *	        bitmap;
  errcode_t	        base_error_code;
} conquest_block_bitmap;

#define CONQUEST_MARK_ERROR 	        0

#define CONQUEST_FLAG_RW		0x01
#define CONQUEST_FLAG_CHANGED		0x02
#define CONQUEST_FLAG_DIRTY		0x04
#define CONQUEST_FLAG_BB_DIRTY		0x20
#define CONQUEST_FLAG_SWAP_BYTES	0x40

/* based on ext2, fields are listed in the order of initialization */
struct conquest_file_system_tag {
  char *                 disk_device_name;
  char *                 ssd_device_name;
  conquest_block_bitmap	*block_map;
  io_channel *           ssd;
  io_channel *           disk;
  errcode_t              magic;  /* why errcode_t? */
  int                    flags;
  conquest_super_block  *super;
  errcode_t (*write_bitmaps)(conquest_file_system *fs);
};

/*
 * conquest_check_if_mounted flags
 */
#define CONQUEST_MF_MOUNTED	   1
#define CONQUEST_MF_ISROOT         2
#define CONQUEST_MF_READONLY	   4

/*
 * For checking structure magic numbers...
 */

#define CONQUEST_CHECK_MAGIC(struct, code) \
	  if ((struct)->magic != (code)) return (code)

/* bitmap.c */
extern errcode_t conquest_alloc_block_bitmap(conquest_file_system *fs,
					     const char *descr,
					     conquest_block_bitmap **ret);
extern errcode_t conquest_free_block_bitmap(conquest_block_bitmap **bmap);

/* closefs.c */
extern errcode_t conquest_flush(conquest_file_system *fs);
extern errcode_t conquest_close(conquest_file_system *fs);

/* freefs.c */
extern errcode_t conquest_free(conquest_file_system *fs);

/* getsize.c */
extern errcode_t conquest_get_device_size(const char *file, int blocksize,
					  blk_t *retblocks);

/* initialize.c */
extern errcode_t 
conquest_initialize(const char *ssd_device_name, io_manager *ssd_manager, 
		    const char *disk_device_name, io_manager *disk_manager,
		    int flags, conquest_super_block *param,
		    conquest_file_system **ret_fs);

/* ismounted.c */
extern errcode_t conquest_check_if_mounted(char *file, int *mount_flags);

/* native.c */
extern int conquest_native_flag(void);

/* rw_bitmaps.c */
extern errcode_t conquest_write_bitmaps(conquest_file_system *fs);

#endif /* _CFS_H */
