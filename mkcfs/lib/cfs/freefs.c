#include <stdlib.h>

#include "cfs.h"
#include "cfs_err.h"
#include "et/com_err.h"

errcode_t conquest_free(conquest_file_system *fs) {
  CONQUEST_CHECK_MAGIC(fs, CONQUEST_ET_MAGIC_CFS_FILESYS);

  /*  if (fs->io) { io_channel_close(fs->io); }*/
  if (fs->ssd_device_name) { free(fs->ssd_device_name); }
  if (fs->disk_device_name) { free(fs->disk_device_name); }
  if (fs->super) { free(fs->super); }
  if (fs->block_map) { conquest_free_block_bitmap(&(fs->block_map)); }
  fs->magic = 0;
  free(fs);
  return 0;
}
