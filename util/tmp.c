#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

char file1[] = "file1";
char file2[] = "file2";
int indent = 3;
char indent_string[10];

int my_open(const char *pathname, int flags, mode_t mode) {
  int fd;
  int i;

  fd = open(pathname, flags, mode);
  if (fd < 0) {
    printf("error open %d\n", fd);
    _exit(fd);
  }
  return fd;
}

ssize_t my_write(int fd, const void *buf, size_t count) {
  int retval;

  retval = write(fd, buf, count);
  if (retval < 0) {
    printf("error write %d\n", retval);
    _exit(retval);
  }
  return retval;
}
       
ssize_t my_read(int fd, void *buf, size_t count) {
  int retval;

  retval = read(fd, buf, count);
  if (retval < 0) {
    printf("error read %d\n", retval);
    _exit(retval);
  }
  return retval;
}

int my_unlink(const char *pathname) {
  int retval;

  retval = unlink(pathname);
  if (retval < 0) {
    printf("error unlink %d\n", retval);
    _exit(retval);
  }  
  return retval;
}

off_t my_lseek(int fildes, off_t offset, int whence) {
  int retval;

  retval = lseek(fildes, offset, whence);
  if (retval < 0) {
    printf("error lseek %d\n", retval);
    _exit(retval);
  }
  return retval;
}

int my_rename(const char *oldpath, const char *newpath) {
  int retval;

  retval = rename(oldpath, newpath);
  if (retval < 0) {
    printf("error rename %d\n", retval);
    _exit(retval);
  }
  return retval;
}


int main(int argc, char *argv[]) {
  int fd1, fd2, fd3;
  char buf1[4096];
  char buf2[4096];
  char buf[4096];
  int i;

  if (argc == 2) {
    indent = atoi(argv[1]);
  }

  if (indent > 10) {
    indent = 10;
  }
  
  for (i = 0; i < indent; i++) {
    indent_string[i] = '\t';
  }
  for (;i < 10; i++) {
    indent_string[i] = 0;
  }

  for (i = 0; i < 4096; i++) {
    buf1[i] = '0' + i % 10;
    buf2[i] = 'a' + i % 26;
    buf[i] = 0;
  }

  printf("%sopen %s\n", indent_string, file1);
  fd1 = my_open(file1, O_RDWR | O_CREAT, 0666);
  /* file1 = "" */

  printf("%swrite %s\n", indent_string, file1);
  my_write(fd1, buf1, 10);
  /* file1 = "0123456789" */

  printf("%sopen %s\n", indent_string, file2);
  fd2 = my_open(file2, O_RDWR | O_CREAT, 0666);
  /* file2 = "" */

  printf("%swrite %s\n", indent_string, file2);
  my_write(fd2, buf2, 10);
  /* file2 = "abcdefghij" */

  printf("%sunlink %s\n", indent_string, file1);
  my_unlink(file1);
  /* <deleted> file1 = "0123456789" */

  printf("%swrite <deleted> %s\n", indent_string, file1);
  my_write(fd1, buf2, 10);
  /* <deleted> file1 = "0123456789abcdefghij" */

  printf("%srename %s %s\n", indent_string, file2, file1);
  my_rename(file2, file1);
  /* file1 = "abcdefghij" */

  printf("%swrite %s\n", indent_string, file1);
  my_write(fd2, buf1, 10);
  /* file1 = "abcdefghij0123456789" */

  printf("%swrite <deleted> %s\n", indent_string, file1);
  my_write(fd1, buf1, 10);
  /* <deleted> file1 = "012345789abcdefghij0123456789" */

  printf("%sopen %s\n", indent_string, file2);
  fd3 = my_open(file2, O_RDWR | O_CREAT, 0666);
  /* file2 = "" */

  printf("%swrite %s\n", indent_string, file2);
  my_write(fd3, buf2, 10);
  /* file2 = "abcdefghij" */

  printf("%srename %s %s\n", indent_string, file2, file1);
  my_rename(file2, file1);
  /* file1 = "abcdefghij" */

  printf("%swrite <first deleted> %s\n", indent_string, file1);
  my_write(fd1, buf2, 10);
  /* <first deleted> file1 = "012345789abcdefghij0123456789abcdefghij" */

  printf("%swrite <second deleted> %s\n", indent_string, file1);
  my_write(fd2, buf2, 10);
  /* <second deleted> file1 = "abcdefghij0123456789abcdefghij" */

  printf("%swrite %s\n", indent_string, file1);
  my_write(fd3, buf1, 10);
  /* file1 = "abcdefghij0123456789"; */

  my_lseek(fd1, 0, SEEK_SET);
  my_lseek(fd2, 0, SEEK_SET);
  my_lseek(fd3, 0, SEEK_SET);

  my_read(fd3, buf, 4096);
  printf("%s %s\n", file1, buf);
  if (strcmp(buf, "abcdefghij0123456789") != 0) {
    return -1;
  }
  my_read(fd2, buf, 4096);
  printf("second deleted %s %s\n", file1, buf);
  if (strcmp(buf, "abcdefghij0123456789abcdefghij") != 0) {
    return -1;
  }
  my_read(fd1, buf, 4096);
  printf("first deleted %s %s\n", file1, buf);
  if (strcmp(buf, "0123456789abcdefghij0123456789abcdefghij") != 0) {
    return -1;
  }

  my_unlink(file1);

  return 0;
}
