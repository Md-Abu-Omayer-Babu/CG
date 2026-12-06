/* Exp 05 - midpoint circle algorithm with p = 1 - r
 *
 * Turbo C++ 3.00 version.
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

void midpointCircle(int xc, int yc, int r, int color) {
    int x, y, p, old, step;

    x = 0;
    y = r;
    p = 1 - r;

    printf("\n  Midpoint circle: one octant (r = %d, p0 = 1 - r = %d)\n", r, p);
    printf("  ------------------------------------------\n");
    printf("   step    x    y    p      next p\n");
    printf("  ------------------------------------------\n");

    step = 0;
    while (x <= y) {
        old = p;
        plot8(xc, yc, x, y, color);

        if (p < 0) {
            p += 2 * x + 3;
        } else {
            p += 2 * (x - y) + 5;
            y--;
        }

        printf("   %4d %4d %4d %5d %8d\n", step++, x, y, old, p);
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

    midpointCircle(cx, cy, r, YELLOW);

    setcolor(WHITE);
    text(15, 10, "Midpoint circle: p = 1 - r");
    text(15, 28, "One octant lists (x, y, p) on the console");
    text(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
