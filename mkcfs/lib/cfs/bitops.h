#ifndef _BITOPS_H
#define _BITOPS_H

#include "cfs.h"

extern int conquest_set_bit(int nr, void *addr);
extern void conquest_warn_bitmap(conquest_block_bitmap *bitmap,
				 int code, unsigned long arg);
extern void conquest_mark_block_bitmap(conquest_block_bitmap *bitmap, 
				       __u32 bitno);

#endif _BITOPS_H
