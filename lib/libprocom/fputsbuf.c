/* fputsbuf.c	1.2	(CARL)	11/26/85	23:01:35 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fputsbuf - put buffer of shortsams
 * takes:
 * 	sp - pointer to a buffer of shorts
 *	n - number of shorts
 * 	iop - file descriptor
 * returns:
 * 	count of shorts written
 * 	-1 on errors
 * 	0 if no output
 * side effects:
 * 	sets up buffer for samples
 * 	if a header is present, it is written.
 */

fputsbuf(sp, n, iop)
	short *sp;
	int n;
	FILE *iop;
{
	if (fb[fileno(iop)].gpflt == 0) {	/* first time? */
		set_sample_size(sizeof(short));
		if (pinit(iop))		/* make sure everything is set up */
			return(-1);
	}
	return(putbytes((char *) sp, sizeof(short), n, iop));
}
