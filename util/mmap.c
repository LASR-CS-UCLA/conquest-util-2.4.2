#include <fcntl.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  void *start = 0;
  size_t length = 4096;
  int prot = PROT_READ;
  int flags = MAP_PRIVATE;
  int fd;
  off_t offset = 0;
  void *data;
  int retval;

  if (argc < 2) {
    printf("mmap <file>\n");
    return 0;
  }

  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    printf("error open\n");
  }
  data = mmap(start, length, prot, flags, fd, offset);
  if (data <= 0) {
    printf("error mmap\n");
  } else {
    printf("%s\n", (char *) data);
  }
  retval = munmap(data, length);
  if (retval < 0) {
    printf("error unmap\n");
  }

  close(fd);

  return 0;
}
