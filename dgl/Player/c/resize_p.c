#include <carl/Player.h>

resize_p(i, n)
	Player *i;
	int n;
{
	register int j = i->P_plen + 1;	/* first new one */

	i->P_plen = n++;	/* 0 to P_plen */
	i->P_pn=(double *)realloc(i->P_pn, n*sizeof(double));
	i->P_ps=(char **)realloc(i->P_ps, n*sizeof(char *));
	i->P_pp=(char **)realloc(i->P_pp, n*sizeof(char *));
	for ( ; j < n; j++) {
		i->P_pn[j] = 0;
		i->P_ps[j] = i->P_pp[j] = 0;
	}
}
