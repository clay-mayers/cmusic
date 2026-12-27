/* fgetlong.c	1.1	(CARL)	3/16/88	16:42:11 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/*
 * fgetlong - get longsam. A longsam is 32 bits wide in the file, whatever
 * the size of a long is here.
 */

fgetlong(fp, iop)
	long *fp;
	FILE *iop;
{
	register int n;
	int x;

	if (ginit(iop, sizeof(int)))
		return(-1);
	if ((n = getbytes((char *) &x, sizeof(int), 1, iop)) <= 0)
		return(n);
	*fp = x;
	return(sizeof(int));		/* success */
}
