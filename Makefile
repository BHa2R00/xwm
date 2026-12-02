CC       = cc

prefix = $(DESTDIR)/usr

LIBS     = -lX11

DEFINES  = $(EXTRA_DEFINES)

DEFINES += -DSOLIDDRAG
DEFINES += -DINFOBANNER

#Virtual Desk
DEFINES += -DVWM

#shaped windows
DEFINES += -DSHAPE
LIBS    += -lXext

DEFINES += -DRANDR
LIBS    += -lXrandr

# mouse support
DEFINES += -DMOUSE

DEFINES += -DSNAP

DEFINES += -DSTDIO

DEFINES += -DCOLOURMAP

# back light support
DEFINES += -DBACK_LIGHT

version = 0.5

distname = xwm-$(version)

#DEFINES += -DXDEBUG  # show some X calls

DEFINES += -DVERSION=\"$(version)\" $(DEBIAN)
CFLAGS  += $(DEFINES) -Os -Wall
CFLAGS  += -W -Wstrict-prototypes -Wpointer-arith -Wcast-align -Wcast-qual -Wshadow -Waggregate-return -Wnested-externs -Winline -Wwrite-strings -Wundef -Wsign-compare -Wmissing-prototypes -Wredundant-decls
LDFLAGS += $(LIBS)

HEADERS  = xwm.h log.h
SRCS     = client.c events.c main.c misc.c new.c screen.c ewmh.c
OBJS     = $(SRCS:.c=.o)

all: xwm

xwm: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)
	rm -f $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f xwm $(OBJS)
