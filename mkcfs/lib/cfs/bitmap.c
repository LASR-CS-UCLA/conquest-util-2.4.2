#include <stdlib.h>
#include <string.h>

#include "cfs.h"
#include "cfs_err.h"

errcode_t conquest_alloc_block_bitmap(conquest_file_system *fs,
				      const char *descr,
				      conquest_block_bitmap **bmap) {
  errcode_t retval = CONQUEST_ET_NO_MEMORY;
  size_t size;

  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);

  fs->write_bitmaps = conquest_write_bitmaps;

  *bmap = malloc(sizeof(conquest_block_bitmap));
  if (!*bmap) {
    return retval;
  }

  if (descr) {
    (*bmap)->description = malloc(strlen(descr) + 1);
    if (!(*bmap)->description) {
      free(*bmap);
      return retval;
    }
    strcpy((*bmap)->description, descr);
  } else {
    (*bmap)->description = NULL;
  }

  (*bmap)->magic = CONQUEST_ET_MAGIC_BLOCK_BITMAP;
  (*bmap)->start = 0;
  (*bmap)->end = fs->super->disk_block_count - 1;
  (*bmap)->fs = fs;
  (*bmap)->base_error_code = CONQUEST_ET_BAD_GENERIC_MARK;

  size = ((*bmap)->end - (*bmap)->start) / 8 + 1;
  (*bmap)->bitmap = malloc(size);
  if (!(*bmap)->bitmap) {
    free((*bmap)->description);
    free(*bmap);
    return retval;
  }
  memset((*bmap)->bitmap, 0, size);
  return 0;
}

errcode_t conquest_free_block_bitmap(conquest_block_bitmap **bmap) {
  if (bmap) {
    if (*bmap) {
      if ((*bmap)->description) {
	free((*bmap)->description);
      }
      free(*bmap);
      *bmap = NULL;
    }
  }
  return 0;
}
