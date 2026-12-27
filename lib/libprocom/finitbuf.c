/* finitbuf.c	1.2	(CARL)	11/26/85	23:01:15 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/* 
 * finitbuf - initialize state for a file 
 */

extern short _samplesize;

finitbuf(iop)
	FILE *iop;
{
	register struct fltbuf *fbp;

	fbp = &fb[fileno(iop)];
	if (fbp->gpflt == 0) {		/* once only */
		fbp->ssize = _samplesize;
		fbp->nback = fbp->bpos = fbp->cpos = 0;
		fbp->gpflt = 1;
	}
	return(0);
}

set_sample_size(size)
	short size;
{
	_samplesize = size;
}
