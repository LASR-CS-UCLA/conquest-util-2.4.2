SRCS = 	lib/cfs/bitmap.c \
	lib/cfs/bitops.c \
	lib/cfs/cfs_err.c \
	lib/cfs/closefs.c \
	lib/cfs/freefs.c \
	lib/cfs/getsize.c \
	lib/cfs/initialize.c \
	lib/cfs/ismounted.c \
	lib/cfs/llseek.c \
	lib/cfs/native.c \
	lib/cfs/rw_bitmaps.c \
	lib/cfs/unix_io.c \
	lib/et/com_err.c \
	lib/et/error_message.c \
	lib/et/et_name.c \
	misc/mkcfs.c
HDRS = 	lib/cfs/cfs.h \
	lib/cfs/cfs_io.h \
	lib/cfs/cfs_err.h \
	lib/et/com_err.h \
	lib/et/error_table.h 

OBJECTS = lib/cfs/bitmap.o \
	lib/cfs/bitops.o \
	lib/cfs/cfs_err.o \
	lib/cfs/closefs.o \
	lib/cfs/freefs.o \
	lib/cfs/getsize.o \
	lib/cfs/initialize.o \
	lib/cfs/ismounted.o \
	lib/cfs/llseek.o \
	lib/cfs/native.o \
	lib/cfs/rw_bitmaps.o \
	lib/cfs/unix_io.o \
	lib/et/com_err.o \
	lib/et/error_message.o \
	lib/et/et_name.o \
	misc/mkcfs.o

CC = gcc
CFLAGS = -g -ansi -Wall -Ilib -I../../conquest-2.4.2/include

EXEC = bin/mkcfs

all:  $(EXEC)

$(EXEC):  $(OBJECTS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJECTS)

clean:
	rm -f $(OBJECTS) core *~ */*~ */*/*~ $(EXEC) 

wc:
	wc $(SRCS) $(HDRS)

depend:
	makedepend -- $(CFLAGS) $(INCLUDES) $(SRCS) $(HDRS) --
# DO NOT DELETE THIS LINE -- make depend depends on it.


