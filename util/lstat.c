#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

extern int lstat(const char *file_name, struct stat *buf);

int main(int argc, char *argv[]) {
  struct stat buf;

  if (argc != 2) {
    printf("lstat <file>\n");
    exit(0);;
  }

  if (lstat(argv[1], &buf) < 0) {
    printf("lstat failed\n");
    exit(1);
  }

  printf("%u %lu %u %u %u %u %u %lu %lu %lu %lu %lu %lu\n",
	 (unsigned int) buf.st_dev, buf.st_ino, buf.st_mode, buf.st_nlink, 
	 buf.st_uid, buf.st_gid, (unsigned int) buf.st_rdev, 
	 buf.st_size, buf.st_blksize, buf.st_blocks,
	 buf.st_atime, buf.st_mtime, buf.st_ctime);

  return 0;  
}
