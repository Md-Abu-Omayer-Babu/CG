/* Exp 04 - Bresenham circle algorithm with d = 3 - 2r
 *
 * Turbo C++ 3.00 version.  Lists one octant (x, y, d) on the console and
 * draws the full circle by eight-way symmetry.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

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

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

void bresenhamCircle(int xc, int yc, int r, int color) {
    int x, y, d, old, step;

    x = 0;
    y = r;
    d = 3 - 2 * r;

    printf("\n  Bresenham circle: one octant (r = %d, d0 = 3 - 2r = %d)\n", r, d);
    printf("  ------------------------------------------\n");
    printf("   step    x    y    d      next d\n");
    printf("  ------------------------------------------\n");

    step = 0;
    while (x <= y) {
        old = d;
        plot8(xc, yc, x, y, color);

        if (d < 0) {
            d += 4 * x + 6;
        } else {
            d += 4 * (x - y) + 10;
            y--;
        }

        printf("   %4d %4d %4d %5d %8d\n", step++, x, y, old, d);
        x++;
    }
}

int main() {
    int cx, cy, r, gd, gm;

    cx = askInt("Centre x", 320);
    cy = askInt("Centre y", 240);
    r  = askInt("Radius", 140);
    if (r < 1) r = 1;

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    bresenhamCircle(cx, cy, r, YELLOW);

    setcolor(WHITE);
    text(15, 10, "Bresenham circle: d = 3 - 2r");
    text(15, 28, "One octant lists (x, y, d) on the console");
    text(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
