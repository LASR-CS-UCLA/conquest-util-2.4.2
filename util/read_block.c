#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int fd;
  int i;
  char buf[4096];
  int offset;
  int block;
  int n_char;

  if (argc < 3) {
    printf("read_block <device> <block> <n_char>\n");
    return 0;
  }

  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    printf("open error, not running as root?\n");
  }
  block = atoi(argv[2]);
  offset = 4096*block;
  if ((lseek(fd, offset, SEEK_SET) - offset) < 0) {
    printf("lseek error\n");
  }
  if (read(fd, buf, 4096) < 0) {
    printf("read error\n");
  }
  n_char = atoi(argv[3]);
  for (i = 0; i < n_char; i++) {
    printf("%c", buf[i]);
  }
  return 0;
}
