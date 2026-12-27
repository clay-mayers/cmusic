#include <carl/cmusic.h>
set stereo;
set funclength = 1K;
ins 0 a;
osc b1 p5 p6 f1 d;
zdelay b2 b1 .1 d d d .5 .05;
out b2 b2;
end;
SINE(f1);
note 0 a 1 .5 440Hz;
ter;
