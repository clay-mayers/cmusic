/* check_waits.c	2.2	(CARL)	1/30/86	16:34:40 */

# include <stdio.h>
# include <carl/Player.h>

/*
 * check_waits -	traverse linked list of Wait_for decision procedures
 * returns:	
 *	count of waits checked
 * side effects:	
 * If Player is runnable, and
 * if decision procedure returns TRUE, then
 * 		- sets running status of Player to P_READY,
 * 		- schedules Player to run as soon as possible.
 */

check_waits()
{
	register struct wait_f *p, *next;
	register int	cnt = 0;

	for (p = wlist; p != NULL; p = next) {
		next = p->f_next;
		if (p->f_pp->P_runstat > P_RUNNING)
			continue;		/* skip unrunnable Players */
		if ((p->f_proc)() == TRUE) {
			p->f_pp->P_runstat = P_READY;
			set_wait(p->f_pp, Now, P_WF);
			if (p->f_flag == ONCE) {
				if (p == wlist)
					wlist = p->f_next;
				else
					p->f_last->f_next = p->f_next;
				if (p->f_next != NULL)
					p->f_next->f_last = p->f_last;
				free((char *) p);
			}
		}
		cnt++;
	}
	return(cnt);
}
