#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  struct dirent *de;
  DIR *dd;
  int fd;

  mkdir("dir", 0777);

  fd = creat("dir/file", O_RDONLY);
  if (fd < 0) {
    printf("creat failed\n");
    exit(1);
  }

  fd = creat("dir/file2", O_RDONLY);
  if (fd < 0) {
    printf("creat failed\n");
    exit(1);
  }

  fd = creat("dir/file3", O_RDONLY);
  if (fd < 0) {
    printf("creat failed\n");
    exit(1);
  }

  dd = opendir("dir");
  if (!dd) {
    printf("opendir failed\n");
    exit(1);
  }
  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }
  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }
  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }

  unlink("dir/file");

  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }

  unlink("dir/file3");

  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }

  fd = creat("dir/file4", O_RDONLY);
  if (fd < 0) {
    printf("creat failed\n");
    exit(1);
  }

  if ((de = readdir(dd))) {
    printf("dir:%s\n", de->d_name);
  }

  return 0;
}

