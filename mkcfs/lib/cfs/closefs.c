#include "cfs.h"
#include "cfs_err.h"
#include "et/com_err.h"

errcode_t conquest_flush(conquest_file_system *fs) {
  unsigned long	fs_state;
  errcode_t retval;

  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);

  fs_state = fs->super->state;

  /*
   * Write out master superblock.  This has to be done
   * separately, since it is located at a fixed location
   */
  io_channel_set_blksize(fs->ssd, SUPERBLOCK_SIZE);
  fs->super->magic = CONQUEST_SSD_SUPER_MAGIC;
  retval = io_channel_write_blk(fs->ssd, CONQUEST_SUPER_BLOCK, 
				-SUPERBLOCK_SIZE, fs->super);
  if (retval) { goto errout; }
  io_channel_set_blksize(fs->ssd, fs->super->ssd_block_size); 

  /*
   * Set the state of the FS to be non-valid.  (The state has
   * already been backed up earlier, and will be restored when
   * we exit.)
   */
  fs->super->state &= ~CONQUEST_VALID_FS;

  /* mirror the superblock at the 0th block on disk */
  if (fs->disk) {
    fs->super->magic = CONQUEST_DISK_SUPER_MAGIC;
    retval = io_channel_write_blk(fs->disk, CONQUEST_SUPER_BLOCK, 
				  -SUPERBLOCK_SIZE, fs->super);
    if (retval) { goto errout; }

    /*
     * If the write_bitmaps() function is present, call it to
     * flush the bitmaps.  This is done this way so that a simple
     * program that doesn't mess with the bitmaps doesn't need to
     * drag in the bitmaps.c code.
     */
    if (fs->write_bitmaps) {
      retval = fs->write_bitmaps(fs);
      if (retval) { goto errout; }
    }
  }
  /*
   * Flush the blocks out to disk
   */
  retval = io_channel_flush(fs->ssd);

 errout:
  fs->super->state = fs_state;
  
  return retval;
}

errcode_t conquest_close(conquest_file_system *fs) {
  errcode_t	retval;
	
  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);

  if (fs->flags & CONQUEST_FLAG_DIRTY) {
    retval = conquest_flush(fs);
    if (retval) { return retval; }
  }

  if (fs->write_bitmaps) {
    retval = fs->write_bitmaps(fs);
    if (retval) { return retval; }
  }

  conquest_free(fs);
  return 0;
}
