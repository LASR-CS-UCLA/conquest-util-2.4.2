COUNT_SRCS = util/count.c
READDIR_SRCS = util/readdir.c
SEGFAULT_SRCS = util/segfault.c
SRCS = $(COUNT_SRCS)

COUNT_OBJECTS = util/count.o
READDIR_OBJECTS = util/readdir.o
SEGFAULT_OBJECTS = util/segfault.o
OBJECTS = $(COUNT_OBJECTS) $(READDIR_OBJECTS) $(SEGFAULT_OBJECTS) 

CC = gcc
CFLAGS = -g -Wall -ansi -Iinclude

COUNT_EXEC = bin/count
COUNT_STRIP_EXEC = bin/count.strip
READDIR_EXEC = bin/readdir
SEGFAULT_EXEC = bin/segfault
SEGFAULT_STRIP_EXEC = bin/segfault.strip
EXEC = $(COUNT_EXEC) $(COUNT_STRIP_EXEC) \
	$(READDIR_EXEC) \
	$(SEGFAULT_EXEC) $(SEGFAULT_STRIP_EXEC)

all:  $(EXEC)

$(COUNT_EXEC):  $(COUNT_OBJECTS)
	$(CC) $(CFLAGS) -o $(COUNT_EXEC) $(COUNT_OBJECTS)

$(COUNT_STRIP_EXEC): $(COUNT_EXEC)
	cp $(COUNT_EXEC) $(COUNT_STRIP_EXEC)
	strip $(COUNT_STRIP_EXEC)

$(READDIR_EXEC):  $(READDIR_OBJECTS)
	$(CC) $(CFLAGS) -o $(READDIR_EXEC) $(READDIR_OBJECTS)

$(SEGFAULT_EXEC):  $(SEGFAULT_OBJECTS)
	$(CC) $(CFLAGS) -o $(SEGFAULT_EXEC) $(SEGFAULT_OBJECTS)

$(SEGFAULT_STRIP_EXEC): $(SEGFAULT_EXEC)
	cp $(SEGFAULT_EXEC) $(SEGFAULT_STRIP_EXEC)
	strip $(SEGFAULT_STRIP_EXEC)

clean:
	rm -f $(OBJECTS) bin/core core $(EXEC) *~ */*~ test.log

depend:
	makedepend -- $(CFLAGS) $(INCLUDES) $(SRCS) $(HDRS) --

wc:
	wc */*

# DO NOT DELETE THIS LINE -- make depend depends on it.


