#include <carl/cmusic.h>
set stereo;
set funclength = 1K;
ins 0 a;
FLTDELAY(b1) 0 p6 1 f1 p5 40 0 0 8000 0 0;
out b1 b1;
end;
SINE(f1);
note 0 a 1 .5 440Hz;
ter;
