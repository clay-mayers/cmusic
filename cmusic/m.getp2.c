#include "mm.head.h"

float getp2(s)
 char s[];
{
    float beat;
    int PV = Verbose;

    if(Mergeflag)Verbose = 0;
    beat = expr(s);
    if(Mergeflag)Verbose = PV;
    if(Tempo >= 0)beat *= (Vars + Tempo)->f;
    if(Offset >= 0)beat += (Vars + Offset)->f;
    return( beat );
}
