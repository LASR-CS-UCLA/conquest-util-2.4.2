#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <linux/fs.h>

#include "cfs.h"
#include "et/com_err.h"

/*
 * Returns the number of blocks in a partition
 */
errcode_t conquest_get_device_size(const char *file, int blocksize,
				   blk_t *retblocks) {
  int fd;
  long size;

  fd = open(file, O_RDONLY);
  if (fd < 0) { return errno; }

  if (ioctl(fd, BLKGETSIZE, &size) >= 0) {
    close(fd);
    *retblocks = size / (blocksize / 512);
    return 0;
  }
  
  return 0;
}
