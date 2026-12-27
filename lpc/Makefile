# cmusic Makefile
# prepared by Victor Lazzarini, 2009

PROG =		lpc

DESTDIR =	../bin
include ../fortran.mk
CFLAGS =	-O -I../include 
LIBS =		-L../lib -lcarl -lieee -L${GFORTLIB} -lgfortran -lm
OBJS =

${PROG}:	${PROG}.o ${OBJS}
		${CC} ${PROG}.o ${OBJS} ${LIBS} -o ${PROG}

install:	${PROG}
		install ${PROG} ${DESTDIR}

clean:
		rm -f *.o ${PROG}
