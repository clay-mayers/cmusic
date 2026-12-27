/* fputshort.c	1.2	(CARL)	11/26/85	23:01:39 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fputshort - write binary short integer (shortsam) on a file
 * takes:
 * 	fp - pointer to short
 * 	iop - file descriptor
 * returns:
 * 	fbp->ssize on success
 * 	-1 on errors
 * 	0 on no output
 * side effects:
 * 	initializes buffer
 * 	writes property list as header, if present for this iop
 * notes:
 * 	see macro for putshort()
 */

fputshort(sp, iop)
	short *sp;
	FILE *iop;
{
	if (fb[fileno(iop)].gpflt == 0) {	/* first time? */
		set_sample_size(sizeof(short));
		if (pinit(iop))		/* make sure everything is set up */
			return(-1);
	}
	if (putbytes((char *) sp, sizeof(short), 1, iop) != 1)
		return(-1);
	return(sizeof(short));
}
