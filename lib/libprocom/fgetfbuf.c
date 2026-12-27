/* fgetfbuf.c	1.3	(CARL)	9/12/86	15:57:44 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fgetfbuf - get buffer of floatsams
 * takes:
 * 	fp - pointer to a buffer of floats
 *	n - number of floats
 * 	iop - file descriptor
 * returns:
 * 	count of floats read
 * 	-1 on errors
 * 	0 if out of input
 * side effects:
 * 	sets up buffer for samples
 * 	if a header is present, it is read in and stored on the
 * 		property list associated with this iop
 */

fgetfbuf(fp, n, iop)
	register float *fp;
	register int n;
	FILE *iop;
{
	if (ginit(iop, sizeof(float)))
		return(-1);
	return(getbytes((char *) fp, sizeof(float), n, iop));
}
