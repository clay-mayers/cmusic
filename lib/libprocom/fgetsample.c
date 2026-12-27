/* fgetsample.c	1.3	(CARL)	9/12/86	16:25:59 */

#include <stdio.h>
#include <carl/carl.h>
#include <carl/defaults.h>
#include <carl/procom.h>


fgetsample(xp, iop)
	float *xp;
	FILE *iop;
{
	register struct fltbuf *fbp;
	register int n;
	float f;
	short s;

	fbp = &fb[fileno(iop)];			/* get fid buffer pointer */
	if (ginit(iop, sizeof(float)))
		return(-1);
	if (fbp->ssize == sizeof(float)) {
		if ((n = getbytes((char *) &f, sizeof(float), 1, iop)) <= 0)
			return(n);
		*xp = f;
	} else {
		if ((n = getbytes((char *) &s, sizeof(short), 1, iop)) <= 0)
			return(n);
		*xp = (float) s / 32767.0;
	}
	return(fbp->ssize);		/* success */
}
