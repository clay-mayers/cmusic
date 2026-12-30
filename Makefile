# makefile for all sources
# Victor Lazzarini, 2009

# set PREFIX to the install location prefix

PREFIX=/usr/local

.PHONY: all progs just_progs install-local check install clean

PROGS =	\
	bicsf \
	cannon \
	cmusic \
	dgl \
	filter \
	fir \
	frm \
	gen \
	help \
	lpc \
	lprev \
	misc \
	noise \
	pvoc \
	rusty \
	show \
	sig \
	sndpath \
	srconv \
	stochist \
	zdelay \
	todac

# K&R code does not build cleanly as modern C, so the style warnings are off.
# The ones that find 32/64-bit bugs (pointers squeezed into ints, long/int
# mixups, wrong printf formats) stay on. Do not add -w: it hides them all.
# -Wno-implicit-function-declaration goes away once prototypes are in place.
WARN = -Wno-implicit-int -Wno-return-type -Wno-implicit-function-declaration \
	-Wno-extra-tokens -Wno-comment -Wno-parentheses -Wno-dangling-else \
	-Wformat -Wno-format-extra-args -Wno-format-security -Wno-unknown-warning-option
ifeq ($(shell uname),Darwin)
WARN += -Wno-return-mismatch -Wno-deprecated-non-prototype -Wno-logical-op-parentheses \
	-Wno-error=int-conversion -Wno-incompatible-function-pointer-types \
	-Wno-incompatible-library-redeclaration \
	-Wshorten-64-to-32 -Wpointer-to-int-cast -Wint-to-pointer-cast
STD = -std=c89
else
STD = -std=gnu89 -fcommon
endif

# CFLAGS given here replaces the CFLAGS in every directory's Makefile, so the
# -D options those Makefiles rely on have to be repeated:
#   bicsf (cmusic soundfile unit generators), P_FLOAT (dgl), MTU (libbicsf)
DEFS = -Dbicsf -DP_FLOAT -DMTU

# Locations of external libraries (portaudio) are not set here. Put them in
# CPPFLAGS and LDFLAGS in the environment; see README.md.
MFLAGS = CFLAGS="-g -O0 $(STD) $(WARN) $(DEFS) -I../../../include -I../../include -I../include" LFLAGS="-L../../lib"

all: progs install-local

progs:	lib/libcarl.a just_progs

just_progs:
	mkdir -p bin
	for file in ${PROGS} ; \
	do \
		echo $${file} ; ( cd $${file} && make ${MFLAGS} ) || exit 1 ; \
	done

lib/libcarl.a:
	cd lib && make ${MFLAGS} install


install-local:  lib/libcarl.a
	for file in ${PROGS} ; \
	do \
		( cd $${file} && make ${MFLAGS} install ) || exit 1 ; \
	done

# Render the test scores and compare them with 32-bit reference output.
check:
	sh tests/check.sh

install:
	sh install.sh ${PREFIX}

clean:	
	cd lib ; rm -f libbicsf.a ;make clean ;
	for file in ${PROGS} ; \
	do \
		cd $${file} ; make ${MFLAGS} clean ; cd ..; \
	done
	if [ -d bin ] ; then cd bin && rm -f * ; fi

