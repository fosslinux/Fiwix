LWIPDIR = .
include Filelists.mk

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

OBJS = $(LWIPNOAPPSFILES:.c=.o)

liblwip.a: $(OBJS)
	$(AR) rcs $@ $(OBJS)

all: liblwip.a

clean:
	rm -f $(OBJS) liblwip.a

