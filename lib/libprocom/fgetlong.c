/* fgetlong.c	1.1	(CARL)	3/16/88	16:42:11 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

fgetlong(fp, iop)
	long *fp;
	FILE *iop;
{
	register int n;

	if (ginit(iop, sizeof(long)))
		return(-1);
	if ((n = getbytes((char *) fp, sizeof(long), 1, iop)) <= 0)
		return(n);
	return(sizeof(long));		/* success */
}
