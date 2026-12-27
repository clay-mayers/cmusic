/* fgetsbuf.c	1.3	(CARL)	9/12/86	16:26:22 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fgetsbuf - get buffer of shortsams
 * takes:
 * 	sp - pointer to a buffer of shorts
 *	n - number of shorts
 * 	iop - file descriptor
 * returns:
 * 	count of shorts read
 * 	-1 on errors
 * 	0 if out of input
 * side effects:
 * 	sets up buffer for samples
 * 	if a header is present, it is read in and stored on the
 * 		property list associated with this iop
 */

fgetsbuf(sp, n, iop)
	short *sp;
	int n;
	FILE *iop;
{
	if (ginit(iop, sizeof(short)))
		return(-1);
	return(getbytes((char *) sp, sizeof(short), n, iop));
}
