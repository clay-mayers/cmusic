/* fputlong.c	1.1	(CARL)	3/16/88	16:45:32 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fputlong - write binary long integer (longsam) on a file
 * takes:
 * 	fp - pointer to long
 * 	iop - file descriptor
 * returns:
 * 	fbp->ssize on success
 * 	-1 on errors
 * 	0 on no output
 * side effects:
 * 	initializes buffer
 * 	writes property list as header, if present for this iop
 * notes:
 * 	see macro for putlong()
 */

fputlong(sp, iop)
	long *sp;
	FILE *iop;
{
	int x;		/* longsams are 32 bits wide in the file */

	if (fb[fileno(iop)].gpflt == 0) {	/* first time? */
		set_sample_size(sizeof(int));
		if (pinit(iop))		/* make sure everything is set up */
			return(-1);
	}
	x = *sp;
	if (putbytes((char *) &x, sizeof(int), 1, iop) != 1)
		return(-1);
	return(sizeof(int));
}
