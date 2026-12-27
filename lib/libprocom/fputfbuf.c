/* fputfbuf.c	1.2	(CARL)	11/26/85	23:01:23 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fputfbuf - put buffer of floatsams
 * takes:
 * 	fp - pointer to a buffer of floats
 *	n - number of floats
 * 	iop - file descriptor
 * returns:
 * 	count of floats written
 * 	-1 on errors
 * 	0 if no output
 * side effects:
 * 	sets up buffer for samples
 * 	if a header is present, it is written.
 */

fputfbuf(fp, n, iop)
	register float *fp;
	register int n;
	FILE *iop;
{
	if (fb[fileno(iop)].gpflt == 0) {	/* first time? */
		set_sample_size(sizeof(float));
		if (pinit(iop))		/* make sure everything is set up */
			return(-1);
	}
	return(putbytes((char *) fp, sizeof(float), n, iop));
}
