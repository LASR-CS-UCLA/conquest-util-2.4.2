#include "cfs.h"

/*
 * For the benefit of those who are trying to port Linux to another
 * architecture, here are some C-language equivalents.  You should
 * recode these in the native assmebly language, if at all possible.
 *
 * C language equivalents written by Theodore Ts'o, 9/26/92.
 * Modified by Pete A. Zaitcev 7/14/95 to be portable to big endian
 * systems, as well as non-32 bit systems.
 */

int conquest_set_bit(int nr, void *addr) {
  int mask, retval;
  unsigned char	*a = (unsigned char *) addr;
  
  a += nr >> 3;
  mask = 1 << (nr & 0x07);
  retval = (mask & *a) != 0;
  *a |= mask;
  return retval;
}

void conquest_warn_bitmap(conquest_block_bitmap *bitmap,
			  int code, unsigned long arg) {
  if (bitmap->description) {
    com_err(0, bitmap->base_error_code + code,
	    "#%u for %s", arg, bitmap->description);
  } else {
    com_err(0, bitmap->base_error_code + code, "#%u", arg);
  }
}

void conquest_mark_block_bitmap(conquest_block_bitmap *bitmap, __u32 bitno) {
  if ((bitno < bitmap->start) || (bitno > bitmap->end)) {
    conquest_warn_bitmap(bitmap, CONQUEST_MARK_ERROR, bitno);
    return;
  }
  conquest_set_bit(bitno - bitmap->start, bitmap->bitmap);
}
