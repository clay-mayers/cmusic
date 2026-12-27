#include <stdlib.h>
#include <strings.h>

/*
 * Header and samples both go through stdio, so they stay in order and can be
 * mixed with fread() and fwrite() on the same FILE.
 */
struct fltbuf {
	char	back[8];	/* bytes read while looking for a header */
	short	nback;		/* number of bytes in back */
	short	bpos;		/* next byte of back to hand out */
	long	cpos;		/* bytes of header read or written so far */
	short	ssize;		/* sample size in bytes */
	char	prop;		/* property list status */
	char	gpflt;		/* set once the header has been looked for or sent */
	struct	proplist *p;	/* bi-directional linked list of properties */
};

extern struct fltbuf fb[];	/* state array for buffers and headers */

#define NO_HEADER 0
#define HDR_PREPED 1
#define HAS_HEADER 2
#define HDR_SENT 2

#define REV_LEVEL "1.0"
