#include "cfs.h"

static int i386_byteorder() {
  int one = 1;
  char *cp = (char *) &one;
  
  return (*cp == 1);
}

int conquest_native_flag() {
  if (i386_byteorder()) {
    return 0;
  }

  return CONQUEST_FLAG_SWAP_BYTES;
}
