CFS_KDEBUG_SRCS = cfs_kdebug.c
GETDENTS_SRCS = getdents.c
GET_FILE_ATTR_SRCS = get_file_attr.c
GET_SUPER_ATTR_SRCS = get_super_attr.c
LSTAT_SRCS = lstat.c
MMAP_SRCS = mmap.c
RB_SRCS = read_block.c
WB_SRCS = write_block.c
SRCS = $(CFS_KDEBUG_SRCS) $(GETDENTS_SRCS) $(GET_FILE_ATTR_SRCS) \
	$(GET_SUPER_ATTR_SRCS) $(LSTAT_SRCS) $(MMAP_SRCS) $(RB_SRCS) \
	$(WB_SRCS)

HDRS = 

CFS_KDEBUG_OBJECTS = cfs_kdebug.o
GETDENTS_OBJECTS = getdents.o
GET_FILE_ATTR_OBJECTS = get_file_attr.o
GET_SUPER_ATTR_OBJECTS = get_super_attr.o
LSTAT_OBJECTS = lstat.o
MMAP_OBJECTS = mmap.o
RB_OBJECTS = read_block.o
WB_OBJECTS = write_block.o
OBJECTS = $(CFS_KDEBUG_OBJECTS) $(GETDENTS_OBJECTS) $(GET_FILE_ATTR_OBJECTS) \
	$(GET_SUPER_ATTR_OBJECTS) $(LSTAT_OBJECTS) $(MMAP_OBJECTS) \
	$(RB_OBJECTS) $(WB_OBJECTS)

CC = gcc
CFLAGS = -g -Wall -ansi -I../../conquest-2.4.2/include
CMODFLAGS = -g -O2 -Wall -D__KERNEL__ -DMODULE -I/usr/src/linux/include

CFS_KDEBUG_MODULE = cfs_kdebug.o
GETDENTS_EXEC = getdents
GET_FILE_ATTR_EXEC = get_file_attr
GET_SUPER_ATTR_EXEC = get_super_attr
LSTAT_EXEC = lstat
MMAP_EXEC = mmap
RB_EXEC = read_block
WB_EXEC = write_block
EXEC = $(CFS_KDEBUG_MODULE) $(GETDENTS_EXEC) $(GET_FILE_ATTR_EXEC) \
	$(GET_SUPER_ATTR_EXEC) $(LSTAT_EXEC) $(MMAP_EXEC) $(RB_EXEC) \
	$(WB_EXEC)

all:  $(EXEC)

$(CFS_KDEBUG_MODULE):  $(CFS_KDEBUG_SRCS)
	$(CC) $(CMODFLAGS) -c $<

$(GETDENTS_EXEC):  $(GETDENTS_OBJECTS)
	$(CC) $(CFLAGS) -o $(GETDENTS_EXEC) $(GETDENTS_OBJECTS)

$(GET_FILE_ATTR_EXEC):  $(GET_FILE_ATTR_OBJECTS)
	$(CC) $(CFLAGS) -o $(GET_FILE_ATTR_EXEC) $(GET_FILE_ATTR_OBJECTS)

$(GET_SUPER_ATTR_EXEC):  $(GET_SUPER_ATTR_OBJECTS)
	$(CC) $(CFLAGS) -o $(GET_SUPER_ATTR_EXEC) $(GET_SUPER_ATTR_OBJECTS)

$(LSTAT_EXEC):  $(LSTAT_OBJECTS)
	$(CC) $(CFLAGS) -o $(LSTAT_EXEC) $(LSTAT_OBJECTS)

$(MMAP_EXEC):  $(MMAP_OBJECTS)
	$(CC) $(CFLAGS) -o $(MMAP_EXEC) $(MMAP_OBJECTS)

$(RB_EXEC):  $(RB_OBJECTS)
	$(CC) $(CFLAGS) -o $(RB_EXEC) $(RB_OBJECTS)

$(WB_EXEC):  $(WB_OBJECTS)
	$(CC) $(CFLAGS) -o $(WB_EXEC) $(WB_OBJECTS)

make:
	make clean
	make

clean:
	rm -f $(OBJECTS) core *~ $(EXEC) 

wc:
	wc $(SRCS) $(HDRS)

depend:
	makedepend -- $(CFLAGS) $(INCLUDES) $(SRCS) $(HDRS) --
# DO NOT DELETE THIS LINE -- make depend depends on it.


