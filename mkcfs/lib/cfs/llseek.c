#include <errno.h>
#include <sys/types.h>
#include <unistd.h>

#include "cfs_io.h"

conquest_loff_t conquest_llseek(int fd, conquest_loff_t offset, int origin) {
  conquest_loff_t result;

  result = lseek(fd, (off_t) offset, origin);
  if (result == -1 && errno == ENOSYS) {
    /*
     * Just in case this code runs on top of an old kernel
     * which does not support the llseek system call
     */
    errno = EINVAL;
  }
  return result;
}
