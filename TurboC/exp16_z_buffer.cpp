/* Exp 16 - Z-buffer (depth-buffer) hidden-surface removal.
 *
 * Three overlapping triangles with different depths and colours are drawn.
 * The depth buffer is 128x96 (each cell covers a 5x5 block of the 640x480
 * screen) so that it fits comfortably in the Turbo C++ 3.00 data segment.
 * The BGI screen itself is the frame buffer.  If memory allows, you can
 * increase ZW/ZH to 160/120 and set BS to 4.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ZW 128
#define ZH 96
#define BS 5
#define MAXT 6

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

struct P3 { double x, y, z; };
struct Tri { P3 v[3]; int color; };

int zbuf[ZW * ZH];

static int roundI(double v) {
    return (int)floor(v + 0.5);
}

static double ask(const char *label, double def) {
    char buf[80];
    printf("%s [%g]: ", label, def);
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return def;
    if (buf[0] == '\0' || buf[0] == '\n') return def;
    return atof(buf);
}

static int askInt(const char *label, int def) {
    return (int)ask(label, (double)def);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

void fillTriangle(Tri *t) {
    double x[3], y[3], z[3];
    double den, sx, sy, w0, w1, w2, depth;
    int i, minx, maxx, miny, maxy, zx, zy, bx, by, idx, d100;

    for (i = 0; i < 3; i++) {
        x[i] = 320 + t->v[i].x;
        y[i] = 240 - t->v[i].y;
        z[i] = t->v[i].z;
    }

    minx = (int)floor(MIN(x[0], MIN(x[1], x[2])) / BS);
    maxx = (int)ceil (MAX(x[0], MAX(x[1], x[2])) / BS);
    miny = (int)floor(MIN(y[0], MIN(y[1], y[2])) / BS);
    maxy = (int)ceil (MAX(y[0], MAX(y[1], y[2])) / BS);
    minx = MAX(minx, 0); miny = MAX(miny, 0);
    maxx = MIN(maxx, ZW - 1); maxy = MIN(maxy, ZH - 1);

    den = (y[1] - y[2]) * (x[0] - x[2]) +
          (x[2] - x[1]) * (y[0] - y[2]);
    if (fabs(den) < 1e-9) return;

    for (zy = miny; zy <= maxy; zy++) {
        for (zx = minx; zx <= maxx; zx++) {
            sx = zx * BS + BS / 2.0;
            sy = zy * BS + BS / 2.0;

            w0 = ((y[1] - y[2]) * (sx - x[2]) +
                  (x[2] - x[1]) * (sy - y[2])) / den;
            w1 = ((y[2] - y[0]) * (sx - x[2]) +
                  (x[0] - x[2]) * (sy - y[2])) / den;
            w2 = 1 - w0 - w1;

            if (w0 < 0 || w1 < 0 || w2 < 0) continue;

            depth = w0 * z[0] + w1 * z[1] + w2 * z[2];
            d100 = (int)floor(depth * 100.0 + 0.5);
            idx = zy * ZW + zx;

            if (d100 > zbuf[idx]) {          /* larger z is nearer */
                zbuf[idx] = d100;
                for (by = 0; by < BS; by++)
                    for (bx = 0; bx < BS; bx++)
                        putpixel(zx * BS + bx, zy * BS + by, t->color);
            }
        }
    }
}

int main() {
    Tri def[MAXT], tri[MAXT];
    int colors[MAXT];
    int n, i, j, gd, gm;
    char label[40];

    def[0].v[0].x = -170; def[0].v[0].y = -110; def[0].v[0].z = -70;
    def[0].v[1].x =  150; def[0].v[1].y = -130; def[0].v[1].z =  50;
    def[0].v[2].x =   10; def[0].v[2].y =  150; def[0].v[2].z =  90;
    def[0].color = RED;

    def[1].v[0].x = -150; def[1].v[0].y =  110; def[1].v[0].z =  60;
    def[1].v[1].x =  170; def[1].v[1].y =   90; def[1].v[1].z = -60;
    def[1].v[2].x =    0; def[1].v[2].y = -160; def[1].v[2].z = -90;
    def[1].color = CYAN;

    def[2].v[0].x = -120; def[2].v[0].y = -170; def[2].v[0].z =  20;
    def[2].v[1].x =  190; def[2].v[1].y =  -30; def[2].v[1].z = -40;
    def[2].v[2].x =   40; def[2].v[2].y =  180; def[2].v[2].z =  70;
    def[2].color = GREEN;

    colors[0] = RED; colors[1] = CYAN; colors[2] = GREEN;
    colors[3] = YELLOW; colors[4] = MAGENTA; colors[5] = LIGHTRED;

    n = askInt("Number of triangles", 3);
    if (n < 2) n = 2;
    if (n > MAXT) n = MAXT;

    for (i = 0; i < n; i++) {
        printf("Triangle %d\n", i + 1);
        for (j = 0; j < 3; j++) {
            P3 d;
            if (i < 3) d = def[i].v[j];
            else { d.x = 0; d.y = 0; d.z = 0; }
            sprintf(label, "  vertex %d x", j + 1); d.x = ask(label, d.x);
            sprintf(label, "  vertex %d y", j + 1); d.y = ask(label, d.y);
            sprintf(label, "  vertex %d z", j + 1); d.z = ask(label, d.z);
            tri[i].v[j] = d;
        }
        tri[i].color = colors[i % MAXT];
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    /* Initialise the depth buffer and the screen (frame buffer). */
    for (i = 0; i < ZW * ZH; i++) zbuf[i] = -32768;
    cleardevice();

    for (i = 0; i < n; i++) fillTriangle(&tri[i]);

    setcolor(WHITE);
    text(10, 8, "Z-buffer hidden-surface removal");
    text(10, 26, "Depth interpolated per cell; larger z is nearer");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
