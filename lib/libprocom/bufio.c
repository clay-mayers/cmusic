/* bufio.c - the one path that header and samples take to and from a file */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * getbytes - read n items of size bytes, after any that getheader() read ahead
 * returns:
 * 	count of whole items read
 * 	0 if out of input
 * 	-1 on errors
 */

getbytes(cp, size, n, iop)
	char *cp;
	int size, n;
	FILE *iop;
{
	register struct fltbuf *fbp;
	register long want, got;

	fbp = &fb[fileno(iop)];
	want = (long) size * n;
	for (got = 0; got < want && fbp->bpos < fbp->nback; got++)
		cp[got] = fbp->back[fbp->bpos++];
	if (got < want)
		got += fread(cp + got, 1, (size_t) (want - got), iop);
	if (got < size && ferror(iop))
		return(-1);
	return((int) (got / size));
}

/*
 * putbytes - write n items of size bytes
 * returns:
 * 	count of items written
 * 	-1 on errors
 */

putbytes(cp, size, n, iop)
	char *cp;
	int size, n;
	FILE *iop;
{
	if (fwrite(cp, (size_t) size, (size_t) n, iop) != n)
		return(-1);
	return(n);
}

/*
 * ginit - before the first sample is read, read the header if there is one
 */

ginit(iop, size)
	FILE *iop;
	int size;
{
	if (fb[fileno(iop)].gpflt == 0) {
		set_sample_size(size);
		getheader(iop);
	}
	return(0);
}

/*
 * forgetheader - call before closing a file that samples were read from.
 *	The state is kept by file descriptor, and the next file opened may
 *	get the same one.
 */

forgetheader(iop)
	FILE *iop;
{
	register struct fltbuf *fbp;

	fbp = &fb[fileno(iop)];
	while (fbp->p != NULL)
		delprop(fbp, fbp->p);
	fbp->nback = fbp->bpos = fbp->cpos = 0;
	fbp->ssize = fbp->prop = fbp->gpflt = 0;
}
