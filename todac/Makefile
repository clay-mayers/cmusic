# cmusic Makefile
# prepared by Victor Lazzarini, 2009
# todac utility


PROG =		todac

DESTDIR =	../bin
CFLAGS =	-O -std=gnu89
# Where to find portaudio. Set these in the environment if it is not in
# /usr/local (see README.md). make's built-in .c.o rule uses CPPFLAGS.
CPPFLAGS ?=	-I/usr/local/include
LDFLAGS ?=	-L/usr/local/lib
LIBS =	        -lm -lportaudio
OBJS =

${PROG}:	${PROG}.o ${OBJS}
		${CC} ${CFLAGS} ${LDFLAGS} ${PROG}.o ${OBJS} ${LIBS} -o ${PROG}

install:
		cp todac ${DESTDIR}

clean:
		rm -f *.o todac
