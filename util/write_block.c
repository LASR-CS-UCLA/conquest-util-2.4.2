#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int fd;
  int offset;
  int block;
  int retval;

  if (argc < 3) {
    printf("write_block <device> <block> <test_string>\n");
    return 0;
  }

  fd = open(argv[1], O_WRONLY);
  if (fd < 0) {
    printf("open error, not running as root?\n");
  }
  block = atoi(argv[2]);
  offset = 4096*block;
  if ((lseek(fd, offset, SEEK_SET) - offset) < 0) {
    printf("lseek error\n");
  }
  if ((retval = write(fd, argv[3], strlen(argv[3]))) < 0) {
    printf("write error, retval %d, errno %d\n", retval, errno);
  }
  return 0;
}
