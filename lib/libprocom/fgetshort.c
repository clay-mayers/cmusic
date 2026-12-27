/* fgetshort.c	1.3	(CARL)	9/12/86	16:26:51 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fgetshort - get shortsam 
 * takes:
 * 	fp - pointer to a short
 * 	iop - file descriptor
 * returns:
 * 	fbp->ssize if successful
 * 	-1 on errors
 * 	0 if out of input
 * side effects:
 * 	sets up buffer for samples
 * 	if a header is present, it is read in and stored on the
 * 		property list associated with this iop
 * notes:
 * 	see the macro for getshort()
 */


fgetshort(sp, iop)
	short *sp;
	FILE *iop;
{
	register int n;

	if (ginit(iop, sizeof(short)))
		return(-1);
	if ((n = getbytes((char *) sp, sizeof(short), 1, iop)) <= 0)
		return(n);
	return(sizeof(short));		/* success */
}
