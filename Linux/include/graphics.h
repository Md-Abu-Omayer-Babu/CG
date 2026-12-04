/*
 * graphics.h  --  small X11 implementation of the Turbo-C / WinBGIm API
 * ---------------------------------------------------------------------
 * For the Computer Graphics Lab programs.  It supports exactly the calls
 * used in the experiments, so the SAME .cpp file also compiles with
 * WinBGIm on Windows:
 *
 *   initgraph, closegraph, cleardevice, setcolor, getcolor, setbkcolor,
 *   putpixel, getpixel, line, rectangle, circle, outtextxy, settextstyle,
 *   delay, getch, kbhit, getmaxx, getmaxy
 *
 * Build:  g++ -std=c++17 prog.cpp -Iinclude -lX11 -o prog
 *
 * Environment variables (only for automated testing, harmless otherwise):
 *   GRAPHICS_DUMP=out.bmp      writes a BMP screenshot when the window closes
 *   GRAPHICS_AUTOCLOSE=1500    closes automatically after 1500 ms at getch()
 */
#ifndef GRAPHICS_H_SHIM
#define GRAPHICS_H_SHIM

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>

#define DETECT 0
#define HORIZ_DIR 0
#define VERT_DIR 1
#define DEFAULT_FONT 0

enum Color {
    BLACK = 0, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHTGRAY,
    DARKGRAY, LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED,
    LIGHTMAGENTA, YELLOW, WHITE
};

inline const int GFX_W = 640;
inline const int GFX_H = 480;

inline const uint32_t gfx_palette[16] = {
    0x000000, 0x0000AA, 0x00AA00, 0x00AAAA, 0xAA0000, 0xAA00AA, 0xAA5500, 0xAAAAAA,
    0x555555, 0x5555FF, 0x55FF55, 0x55FFFF, 0xFF5555, 0xFF55FF, 0xFFFF55, 0xFFFFFF
};

struct GfxText { int x, y, color; std::string s; };

inline Display*  gfx_dpy      = nullptr;
inline Window    gfx_win      = 0;
inline Pixmap    gfx_pm       = 0;
inline GC        gfx_gc       = nullptr;
inline XImage*   gfx_img      = nullptr;
inline uint32_t* gfx_fb       = nullptr;
inline XFontStruct* gfx_font  = nullptr;
inline int       gfx_ascent   = 10;
inline int       gfx_color    = WHITE;
inline int       gfx_bkcolor  = BLACK;
inline int       gfx_pending  = -1;
inline std::vector<GfxText> gfx_texts;

inline uint32_t gfx_rgb(int c) {
    if (c < 0 || c > 15) c = WHITE;
    return gfx_palette[c];
}

inline void gfx_put_raw(int x, int y, uint32_t rgb) {
    if (x >= 0 && x < GFX_W && y >= 0 && y < GFX_H)
        gfx_fb[y * GFX_W + x] = rgb;
}

/* ---------------------------------------------------------------- text --- */
inline void gfx_draw_texts() {
    if (!gfx_dpy || !gfx_pm || !gfx_font) return;
    XSetFont(gfx_dpy, gfx_gc, gfx_font->fid);
    for (size_t i = 0; i < gfx_texts.size(); ++i) {
        const GfxText& t = gfx_texts[i];
        XSetForeground(gfx_dpy, gfx_gc, gfx_rgb(t.color));
        XDrawString(gfx_dpy, gfx_pm, gfx_gc, t.x, t.y + gfx_ascent,
                    t.s.c_str(), (int)t.s.size());
    }
}

/* --------------------------------------------------------------- flush --- */
inline void gfx_flush() {
    if (!gfx_dpy || !gfx_img || !gfx_pm) return;
    XPutImage(gfx_dpy, gfx_pm, gfx_gc, gfx_img, 0, 0, 0, 0, GFX_W, GFX_H);
    gfx_draw_texts();
    XCopyArea(gfx_dpy, gfx_pm, gfx_win, gfx_gc, 0, 0, GFX_W, GFX_H, 0, 0);
    XFlush(gfx_dpy);
}

/* ----------------------------------------------------------- screenshot --- */
inline void gfx_put16(unsigned char* p, int v) { p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); }
inline void gfx_put32(unsigned char* p, uint32_t v) {
    p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16); p[3] = (unsigned char)(v >> 24);
}

inline void gfx_dump_bmp(const char* path) {
    if (!gfx_dpy || !gfx_pm) return;
    XImage* shot = XGetImage(gfx_dpy, gfx_pm, 0, 0, GFX_W, GFX_H, AllPlanes, ZPixmap);
    if (!shot) return;
    FILE* f = fopen(path, "wb");
    if (!f) { XDestroyImage(shot); return; }

    int rowBytes = (GFX_W * 3 + 3) & ~3;
    unsigned char head[54] = {0};
    head[0] = 'B'; head[1] = 'M';
    gfx_put32(head + 2, (uint32_t)(54 + rowBytes * GFX_H));
    gfx_put32(head + 10, 54);
    gfx_put32(head + 14, 40);
    gfx_put32(head + 18, (uint32_t)GFX_W);
    gfx_put32(head + 22, (uint32_t)GFX_H);
    gfx_put16(head + 26, 1);
    gfx_put16(head + 28, 24);
    gfx_put32(head + 34, (uint32_t)(rowBytes * GFX_H));
    gfx_put32(head + 38, 2835);
    gfx_put32(head + 42, 2835);
    fwrite(head, 1, 54, f);

    std::vector<unsigned char> row(rowBytes, 0);
    for (int y = GFX_H - 1; y >= 0; --y) {
        for (int x = 0; x < GFX_W; ++x) {
            unsigned long p = XGetPixel(shot, x, y);
            row[x * 3 + 0] = (unsigned char)(p & 0xFF);
            row[x * 3 + 1] = (unsigned char)((p >> 8) & 0xFF);
            row[x * 3 + 2] = (unsigned char)((p >> 16) & 0xFF);
        }
        fwrite(row.data(), 1, rowBytes, f);
    }
    fclose(f);
    XDestroyImage(shot);
}

/* ---------------------------------------------------------- lifecycle --- */
inline void closegraph() {
    if (!gfx_dpy) return;
    gfx_flush();
    const char* dump = getenv("GRAPHICS_DUMP");
    if (dump && *dump) gfx_dump_bmp(dump);

    if (gfx_img) {
        gfx_img->data = nullptr;      /* framebuffer is static, do not free it */
        XDestroyImage(gfx_img);
        gfx_img = nullptr;
    }
    if (gfx_pm) { XFreePixmap(gfx_dpy, gfx_pm); gfx_pm = 0; }
    if (gfx_gc) { XFreeGC(gfx_dpy, gfx_gc); gfx_gc = nullptr; }
    if (gfx_font) { XFreeFont(gfx_dpy, gfx_font); gfx_font = nullptr; }
    XDestroyWindow(gfx_dpy, gfx_win);
    XCloseDisplay(gfx_dpy);
    gfx_dpy = nullptr;
    gfx_texts.clear();
}

inline void initgraph(int* gd, int* gm, const char* path) {
    (void)path;
    if (gd) *gd = DETECT;
    if (gm) *gm = 0;

    gfx_dpy = XOpenDisplay(nullptr);
    if (!gfx_dpy) {
        std::fprintf(stderr, "graphics.h (X11): cannot open display. Is DISPLAY set?\n");
        std::exit(1);
    }
    int scr = DefaultScreen(gfx_dpy);
    gfx_win = XCreateSimpleWindow(gfx_dpy, RootWindow(gfx_dpy, scr),
                                  0, 0, GFX_W, GFX_H, 0,
                                  BlackPixel(gfx_dpy, scr),
                                  BlackPixel(gfx_dpy, scr));
    XSizeHints hints;
    std::memset(&hints, 0, sizeof(hints));
    hints.flags = PMinSize | PMaxSize;
    hints.min_width = hints.max_width = GFX_W;
    hints.min_height = hints.max_height = GFX_H;
    XSetWMNormalHints(gfx_dpy, gfx_win, &hints);
    XStoreName(gfx_dpy, gfx_win, "Computer Graphics Lab  (graphics.h / X11)");

    Atom wmDelete = XInternAtom(gfx_dpy, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(gfx_dpy, gfx_win, &wmDelete, 1);
    XSelectInput(gfx_dpy, gfx_win, ExposureMask | KeyPressMask | StructureNotifyMask);

    gfx_gc = XCreateGC(gfx_dpy, gfx_win, 0, nullptr);
    gfx_font = XLoadQueryFont(gfx_dpy, "fixed");
    if (!gfx_font) gfx_font = XLoadQueryFont(gfx_dpy, "9x15");
    if (gfx_font) {
        XSetFont(gfx_dpy, gfx_gc, gfx_font->fid);
        gfx_ascent = gfx_font->ascent;
    }

    gfx_pm = XCreatePixmap(gfx_dpy, gfx_win, GFX_W, GFX_H,
                           (unsigned)DefaultDepth(gfx_dpy, scr));
    gfx_fb = (uint32_t*)std::calloc((size_t)GFX_W * GFX_H, sizeof(uint32_t));
    Visual* vis = DefaultVisual(gfx_dpy, scr);
    gfx_img = XCreateImage(gfx_dpy, vis, (unsigned)DefaultDepth(gfx_dpy, scr),
                           ZPixmap, 0, (char*)gfx_fb, GFX_W, GFX_H, 32, 0);
    if (!gfx_img) {
        std::fprintf(stderr, "graphics.h (X11): XCreateImage failed.\n");
        std::exit(1);
    }
    gfx_img->red_mask   = vis->red_mask;
    gfx_img->green_mask = vis->green_mask;
    gfx_img->blue_mask  = vis->blue_mask;

    gfx_color = WHITE;
    gfx_bkcolor = BLACK;
    gfx_texts.clear();
    XMapWindow(gfx_dpy, gfx_win);
    for (;;) {                          /* wait until the window is viewable */
        XEvent e;
        XNextEvent(gfx_dpy, &e);
        if (e.type == MapNotify) break;
    }
    XSetInputFocus(gfx_dpy, gfx_win, RevertToParent, CurrentTime);
    gfx_flush();
}

/* ------------------------------------------------------------- pixels --- */
inline void putpixel(int x, int y, int color) {
    gfx_put_raw(x, y, gfx_rgb(color));
}

inline int getpixel(int x, int y) {
    if (x < 0 || x >= GFX_W || y < 0 || y >= GFX_H) return BLACK;
    uint32_t p = gfx_fb[y * GFX_W + x];
    for (int i = 0; i < 16; ++i)
        if (gfx_palette[i] == p) return i;
    return WHITE;
}

inline int getmaxx() { return GFX_W - 1; }
inline int getmaxy() { return GFX_H - 1; }

/* ------------------------------------------------------------- colors --- */
inline void setcolor(int c) { gfx_color = (c < 0 || c > 15) ? WHITE : c; }
inline int  getcolor() { return gfx_color; }
inline void setbkcolor(int c) { gfx_bkcolor = (c < 0 || c > 15) ? BLACK : c; }

inline void cleardevice() {
    if (!gfx_fb) return;
    uint32_t rgb = gfx_rgb(gfx_bkcolor);
    for (int i = 0; i < GFX_W * GFX_H; ++i) gfx_fb[i] = rgb;
    gfx_texts.clear();
}

/* --------------------------------------------------------- primitives --- */
inline void line(int x1, int y1, int x2, int y2) {
    int dx = std::abs(x2 - x1);
    int sx = (x1 < x2) ? 1 : -1;
    int dy = -std::abs(y2 - y1);
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx + dy;
    uint32_t rgb = gfx_rgb(gfx_color);
    for (;;) {
        gfx_put_raw(x1, y1, rgb);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

inline void rectangle(int l, int t, int r, int b) {
    line(l, t, r, t);
    line(r, t, r, b);
    line(r, b, l, b);
    line(l, b, l, t);
}

inline void gfx_circle8(int xc, int yc, int x, int y, uint32_t rgb) {
    gfx_put_raw(xc + x, yc + y, rgb); gfx_put_raw(xc - x, yc + y, rgb);
    gfx_put_raw(xc + x, yc - y, rgb); gfx_put_raw(xc - x, yc - y, rgb);
    gfx_put_raw(xc + y, yc + x, rgb); gfx_put_raw(xc - y, yc + x, rgb);
    gfx_put_raw(xc + y, yc - x, rgb); gfx_put_raw(xc - y, yc - x, rgb);
}

inline void circle(int xc, int yc, int r) {
    if (r < 0) return;
    uint32_t rgb = gfx_rgb(gfx_color);
    int x = 0, y = r, d = 1 - r;
    while (x <= y) {
        gfx_circle8(xc, yc, x, y, rgb);
        if (d < 0) d += 2 * x + 3;
        else { d += 2 * (x - y) + 5; --y; }
        ++x;
    }
}

/* --------------------------------------------------------------- text --- */
inline void outtextxy(int x, int y, const char* s) {
    GfxText t;
    t.x = x; t.y = y; t.color = gfx_color; t.s = s ? s : "";
    gfx_texts.push_back(t);
}

inline void settextstyle(int, int, int) { /* fixed font in this shim */ }

/* --------------------------------------------------------------- input --- */
inline int gfx_getch() {
    gfx_flush();
    const char* ac = getenv("GRAPHICS_AUTOCLOSE");
    if (ac && std::atoi(ac) > 0) {
        usleep((useconds_t)std::atoi(ac) * 1000);
        closegraph();
        std::exit(0);
    }
    if (gfx_pending >= 0) {
        int c = gfx_pending;
        gfx_pending = -1;
        return c;
    }
    for (;;) {
        XEvent e;
        XNextEvent(gfx_dpy, &e);
        if (e.type == Expose) {
            gfx_flush();
        } else if (e.type == KeyPress) {
            char buf[8] = {0};
            KeySym ks;
            XLookupString((XKeyEvent*)&e, buf, sizeof(buf) - 1, &ks, nullptr);
            return (unsigned char)buf[0];
        } else if (e.type == ClientMessage) {
            closegraph();
            std::exit(0);
        }
    }
}

inline int gfx_kbhit() {
    if (gfx_pending >= 0) return 1;
    while (gfx_dpy && XPending(gfx_dpy)) {
        XEvent e;
        XNextEvent(gfx_dpy, &e);
        if (e.type == Expose) {
            gfx_flush();
        } else if (e.type == KeyPress) {
            char buf[8] = {0};
            KeySym ks;
            XLookupString((XKeyEvent*)&e, buf, sizeof(buf) - 1, &ks, nullptr);
            gfx_pending = (unsigned char)buf[0];
            return 1;
        } else if (e.type == ClientMessage) {
            closegraph();
            std::exit(0);
        }
    }
    return 0;
}

inline void delay(int ms) {
    gfx_flush();
    if (ms > 0) usleep((useconds_t)ms * 1000);
}

#endif /* GRAPHICS_H_SHIM */
