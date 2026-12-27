# cmusic Makefile
# prepared by Victor Lazzarini, 2009

all:
	cd Player; make 
	cd misc; make

# misc is left out: it has an ispell and other names that clash with system tools
install:
	cd Player/c; make install

clean: 
	cd Player; make clean; cd ..;
	cd misc; make clean; cd ..;

