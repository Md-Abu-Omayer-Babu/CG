/* conio.h -- tiny shim so lab programs written for Turbo C / WinBGIm
 * compile unchanged on Linux.  getch()/kbhit() are implemented by the
 * X11 graphics.h shim. */
#ifndef CONIO_H_SHIM
#define CONIO_H_SHIM

#include <graphics.h>

inline int getch() { return gfx_getch(); }
inline int kbhit() { return gfx_kbhit(); }

#endif /* CONIO_H_SHIM */
