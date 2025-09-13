# fiwix/net/Makefile
#
# Copyright 2023, Jordi Sanfeliu. All rights reserved.
# Distributed under the terms of the Fiwix License.
#

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

OBJS = domains.o socket.o packet.o unix.o if.o
DIRS = lwip

all: $(OBJS)
	@for n in $(DIRS) ; do (cd $$n ; $(MAKE)) || exit ; done

clean:
	rm -f *.o
	@for n in $(DIRS) ; do (cd $$n ; $(MAKE) clean) || exit ; done

