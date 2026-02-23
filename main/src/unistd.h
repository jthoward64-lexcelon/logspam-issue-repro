/*
Credit:

   David Chisnall
   http://comments.gmane.org/gmane.comp.desktop.etoile.devel/1556

See https://github.com/llvm/llvm-project/issues/5118
*/

#ifdef __block
#undef __block
#include_next "unistd.h"
#define __block __attribute__((__blocks__(byref)))
#else
#include_next "unistd.h"
#endif
