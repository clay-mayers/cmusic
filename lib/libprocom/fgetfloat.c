/* fgetfloat.c	1.3	(CARL)	9/12/86	15:58:07 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fgetfloat - get floatsam 
 * takes:
 * 	fp - pointer to a float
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
 * 	see the macro for getfloat()
 */


fgetfloat(fp, iop)
	float *fp;
	FILE *iop;
{
	register int n;

	if (ginit(iop, sizeof(float)))
		return(-1);
	if ((n = getbytes((char *) fp, sizeof(float), 1, iop)) <= 0)
		return(n);
	return(sizeof(float));		/* success */
}
