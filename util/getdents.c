typedef unsigned long long __u64;
typedef long long __s64;

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <asm/unistd.h>
#include <unistd.h>
#include <linux/types.h>
#include <linux/dirent.h>
#include <linux/unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/syscall.h>


_syscall3(int, getdents64, unsigned int, fd, struct dirent64 *, dirp, 
	  unsigned int, count);

int main(int argc, char *argv[]) {
  struct dirent64 dirp;
  int fd;
  int i;
  int retval;

  if (argc != 2) {
    printf("getdents64 <dir>\n");
    return 0;
  }

  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    printf("open error, not running as root?\n");
  }

  for (i = 0; (retval = getdents64(fd, &dirp, i)); i++) {
    switch(retval) {
      case -1:
	switch(errno) {
  	  case EINVAL:
	    /*	    printf("getdents64:  invalid argument %d\n", i);*/
	    break;
  	  default:
	    printf("getdents64 failed:  errno:  %d\n", errno);
	    exit(1);
	}
	break;
      case 0:
	exit(0);
	break;
      default:
	switch(dirp.d_type) {
	  case 4:
	    printf("%d dir %s\n", i, dirp.d_name);
	    break;
	  case 8:
	    printf("%d file %s\n", i, dirp.d_name);
	    break;
	  case 16:
	    printf("%d symlink %s\n", i, dirp.d_name);
	    break;
  	  default:
	    printf("%d unknown type %d %s\n", i, dirp.d_type, dirp.d_name);
	    break;
	}
	break;
    }
  }
  return 0;
}
