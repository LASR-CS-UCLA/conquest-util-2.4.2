#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "cfs.h"
#include "cfs_err.h"
#include "cfs_io.h"

extern int fsync(int);

static errcode_t unix_open(const char *name, int flags, io_channel **channel);
static errcode_t unix_write_blk(io_channel *channel, unsigned long block,
				int count, const void *data);
static errcode_t unix_set_blksize(io_channel *channel, int blksize);
static errcode_t unix_flush(io_channel *channel);


static io_manager struct_unix_manager = {
  unix_open,
  unix_set_blksize,
  unix_write_blk,
  unix_flush
};

struct unix_private_data {
  int magic;
  int dev;
  char *buf;
  int buf_block_nr;
};

/* TODO, create ssd manager */
io_manager *ssd_io_manager = &struct_unix_manager; 
io_manager *unix_io_manager = &struct_unix_manager;

static errcode_t unix_open(const char *name, int flags, io_channel **channel) {
  io_channel *io = NULL;
  struct unix_private_data *data = NULL;
  errcode_t retval = CONQUEST_ET_NO_MEMORY;

  if (!name) {
    return CONQUEST_ET_BAD_DEVICE_NAME;
  }

  io = malloc(sizeof(io_channel));
  if (!io) { return retval; }
  memset(io, 0, sizeof(io_channel));

  io->name = malloc(strlen(name) + 1);
  if (!io->name) {
    goto cleanup1;
  }

  data = malloc(sizeof(struct unix_private_data));
  if (!data) {
    goto cleanup2;
  }
  memset(data, 0, sizeof(struct unix_private_data));

  io->block_size = 4096; /* will be overriden in initialize.c */

  data->buf = malloc(sizeof(io->block_size));
  if (!data->buf) {
    goto cleanup3;
  }

  io->magic = CONQUEST_ET_MAGIC_IO_CHANNEL;
  strcpy(io->name, name);
  io->manager = unix_io_manager;
  io->private_data = data;
  io->refcount = 1;

  data->magic = CONQUEST_ET_MAGIC_UNIX_IO_CHANNEL;
  data->buf_block_nr = -1;
  if (flags & IO_FLAG_RW) {
    data->dev = open(name, O_RDWR);
  } else {
    data->dev = open(name, O_RDONLY);
  }
  if (data->dev < 0) {
    retval = errno;
    goto cleanup4;
  }
  *channel = io;
  return 0;

 cleanup4:
  free(data->buf);

 cleanup3:
  free(data);

 cleanup2:
  free(io->name);

 cleanup1:
  free(io);
  return retval;
}

static errcode_t unix_set_blksize(io_channel *channel, int blksize) {
  struct unix_private_data *data;

  CONQUEST_CHECK_MAGIC(channel, CONQUEST_ET_MAGIC_IO_CHANNEL);
  data = (struct unix_private_data *) channel->private_data;
  CONQUEST_CHECK_MAGIC(data, CONQUEST_ET_MAGIC_UNIX_IO_CHANNEL);

  if (channel->block_size != blksize) {
    channel->block_size = blksize;
    free(data->buf);
    data->buf = malloc(blksize);
    if (!data->buf) {
      return CONQUEST_ET_NO_MEMORY;
    }
    data->buf_block_nr = -1;
  }
  return 0;
}

static errcode_t unix_write_blk(io_channel *channel, unsigned long block,
				int count, const void *buf) {
  struct unix_private_data *data;
  size_t size;
  conquest_loff_t location;
  errcode_t retval;
  int actual = 0;

  CONQUEST_CHECK_MAGIC(channel, CONQUEST_ET_MAGIC_IO_CHANNEL);
  data = (struct unix_private_data *) channel->private_data;
  CONQUEST_CHECK_MAGIC(data, CONQUEST_ET_MAGIC_UNIX_IO_CHANNEL);

  if (count == 1) {
    size = channel->block_size;
  } else {
    if (count < 0) {
      data->buf_block_nr = -1; 	/* Invalidate the cache */
      size = -count;
    } else {
      size = count*channel->block_size;
    }
  } 

  location = (conquest_loff_t) block*channel->block_size;

  printf("unix_write_blk:  at offset %ld write size %d\n", location, size);

  if (conquest_llseek(data->dev, location, SEEK_SET) != location) {
    if (errno) {
      retval = errno;
    } else {
      retval = CONQUEST_ET_LLSEEK_FAILED;
    }
    return retval;
  }
	
  actual = write(data->dev, buf, size);
  if (actual != size) {
    retval = CONQUEST_ET_SHORT_WRITE;
    return retval;
  }
  
  /* not sure what this does */
  if ((count == 1) && (block == data->buf_block_nr)) {
    memcpy(data->buf, buf, size); /* Update the cache for read I guess */
  }

  return 0;
}

/*
 * Flush data buffers to disk.  
 */
static errcode_t unix_flush(io_channel *channel) {
  struct unix_private_data *data;
  
  CONQUEST_CHECK_MAGIC(channel, CONQUEST_ET_MAGIC_IO_CHANNEL);
  data = (struct unix_private_data *) channel->private_data;
  CONQUEST_CHECK_MAGIC(data, CONQUEST_ET_MAGIC_UNIX_IO_CHANNEL);
	
  fsync(data->dev);
  return 0;
}


