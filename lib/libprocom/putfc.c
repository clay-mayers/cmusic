/* putfc.c	1.2	(CARL)	11/26/85	23:02:08 */

#include <stdio.h>
#include <carl/defaults.h>
#include <carl/carl.h>
#include <carl/procom.h>

/* 
 * putfc - write single char on floatsam file 
 * note: ch == EOF signals the end of a header.  The routine then
 * 	alligns the data stream for subsequent sample data.
 *	Note that this means the kind of sample data must have been
 *	previously set, or be indicated as a property in the header
 *	being written.
 */

putfc(ch, iop)
	int ch;		/* int, so that EOF differs from every char */
	FILE *iop;
{
	register struct fltbuf *fbp;
	register char *p;

	fbp = &fb[fileno(iop)];
	if (finitbuf(iop))
		return(-1);

	if (ch == EOF) {	/* end of header, align for samples */
		if ((p = getprop(iop, H_FORMAT)) != NULL) {
		    if (!strcmp(p, H_FLOATSAM))
			fbp->ssize = sizeof(float);
		    else 
			fbp->ssize = sizeof(short);
		}
		for ( ; fbp->cpos % fbp->ssize != 0; fbp->cpos++)
			if (putc('\0', iop) == EOF)
				return(-1);
	} else {
		if (putc(ch, iop) == EOF)
			return(-1);
		fbp->cpos++;
	}
	return(sizeof(char));
}
