#include "cfs.h"
#include "cfs_err.h"
#include "cfs_io.h"
#include "et/com_err.h"

errcode_t conquest_write_block_bitmap(conquest_file_system *fs) {
  char *block_bitmap = fs->block_map->bitmap;
  errcode_t retval;
  blk_t blk = CONQUEST_BLOCK_BITMAP_BLOCK;
  size_t size;

  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);
  
  if (!(fs->flags & CONQUEST_FLAG_RW)) {
    return CONQUEST_ET_RO_FILSYS; 
  }
  if (!block_bitmap) { return 0; }

  size = (fs->block_map->end - fs->block_map->start)/8 + 1;

  retval = io_channel_write_blk(fs->ssd, blk, 
				(size/fs->ssd->block_size + 
				 ((size % fs->ssd->block_size) != 0)), 
				block_bitmap);

  if (retval) {
    return CONQUEST_ET_BLOCK_BITMAP_WRITE;
  }

  fs->flags |= CONQUEST_FLAG_CHANGED;
  fs->flags &= ~CONQUEST_FLAG_BB_DIRTY;

  return 0;
}

errcode_t conquest_write_bitmaps(conquest_file_system *fs) {
  errcode_t retval;
  
  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);

  if (fs->block_map && (fs->flags & CONQUEST_FLAG_BB_DIRTY)) {
    retval = conquest_write_block_bitmap(fs);
    if (retval) { return retval; }
  }

  return 0;
}	
