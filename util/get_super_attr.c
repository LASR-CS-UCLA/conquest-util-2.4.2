#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>


#include "conquest_fs.h"

extern int errno;

int main(int argc, char *argv[]) {
  int fd;
  char buf[CONQUEST_MAX_IOCTL_BUFFER_SIZE];
  int err;

  if (argc != 2) {
    printf("get_super_attr <root>\n");
    return 0;
  }

  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    printf("open failed\n");
    return -1;
  } else {
    printf("open succeeded\n");
  }

  memset(buf, 0, CONQUEST_MAX_IOCTL_BUFFER_SIZE);
  if ((err = ioctl(fd, CONQUEST_IOC_GET_SUPER_ATTR, buf)) < 0) {
    printf("ioctl failed %d\n", errno);
    return -1;
  } else {
    printf("ioctl succeeded\n");
  }
  printf("%s\n", buf);

  return 0;  
}
