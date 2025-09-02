LWIPDIR = .
include Filelists.mk

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

OBJS = $(LWIPNOAPPSFILES:.c=.o)

liblwip.a: $(OBJS)
	$(AR) rcs $@ $<

all: liblwip.a

clean:
	rm -f *.o liblwip.a

