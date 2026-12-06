/* Exp 02 - Bresenham line algorithm for all octants (integer arithmetic only)
 *
 * Turbo C++ 3.00 version.  The decision parameter err = dx - dy and 2*err
 * are printed at every step.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define PI 3.14159265358979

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

void bresenham(int x1, int y1, int x2, int y2, int color, int printTable) {
    int dx, dy, sx, sy, err, step, e2;

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);
    sx = (x1 < x2) ? 1 : -1;
    sy = (y1 < y2) ? 1 : -1;
    err = dx - dy;
    step = 0;

    if (printTable) {
        printf("\n  step    x    y    err    2*err\n");
        printf("  ------------------------------------\n");
    }

    for (;;) {
        putpixel(x1, y1, color);
        if (printTable)
            printf("  %4d %4d %4d %6d %6d\n", step, x1, y1, err, 2 * err);

        if (x1 == x2 && y1 == y2) break;

        e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
        step++;
    }
}

int main() {
    int x1, y1, x2, y2, k, ex, ey, gd, gm;
    double a;

    x1 = askInt("Start x", 80);
    y1 = askInt("Start y", 380);
    x2 = askInt("End x", 560);
    y2 = askInt("End y", 120);

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    bresenham(x1, y1, x2, y2, YELLOW, 1);

    /* A fan of eight lines from the centre shows all octants. */
    for (k = 0; k < 8; k++) {
        a = k * 45.0 * PI / 180.0;
        ex = 320 + roundI(120 * cos(a));
        ey = 240 + roundI(120 * sin(a));
        bresenham(320, 240, ex, ey, DARKGRAY, 0);
    }

    setcolor(WHITE);
    text(15, 10, "Bresenham line - all octants (integer only)");
    text(15, 28, "Decision parameter table printed on the console");
    text(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
