#ifndef _CFS_IO_H
#define _CFS_IO_H

#include "et/com_err.h"

typedef long conquest_loff_t;

typedef struct io_manager_tag io_manager;

typedef struct io_channel_tag {
  errcode_t magic;
  io_manager *  manager;
  char *        name;
  unsigned long block_size;
  void *        private_data;
  int           refcount;
} io_channel;

struct io_manager_tag {
  errcode_t (*open)(const char *name, int flags, io_channel **channel);
  errcode_t (*set_blksize)(io_channel *channel, int blksize);
  errcode_t (*write_blk)(io_channel *channel, unsigned long block,
			 int count, const void *data);
  errcode_t (*flush)(io_channel *channel);
};

#define IO_FLAG_RW	1

/*
 * Convenience functions....
 */
#define io_channel_write_blk(c,b,n,d)	((c)->manager->write_blk((c),b,n,d))
#define io_channel_set_blksize(c,s)	((c)->manager->set_blksize((c),s))
#define io_channel_flush(c) 		((c)->manager->flush((c)))

extern io_manager *ssd_io_manager;
extern io_manager *unix_io_manager;

extern conquest_loff_t conquest_llseek(int, conquest_loff_t, int);

#endif /* _CFS_IO_H */
