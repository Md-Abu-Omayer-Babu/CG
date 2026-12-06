/* Exp 03 - circle by (a) eight-way symmetry, (b) the second-order polynomial
 *          x^2 + y^2 = r^2, and (c) the trigonometric equations
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

void circleSymmetric(int xc, int yc, int r, int color) {
    int x, y, end;
    end = (int)(r / sqrt(2.0));
    for (x = 0; x <= end; x++) {
        y = roundI(sqrt((double)r * r - (double)x * x));
        plot8(xc, yc, x, y, color);
    }
}

void circlePolynomial(int xc, int yc, int r, int color) {
    int x, y;
    for (x = -r; x <= r; x++) {
        y = roundI(sqrt((double)r * r - (double)x * x));
        putpixel(xc + x, yc + y, color);
        putpixel(xc + x, yc - y, color);
    }
}

void circleTrig(int xc, int yc, int r, int color) {
    double deg, t;
    for (deg = 0; deg < 360.0; deg += 0.25) {
        t = deg * PI / 180.0;
        putpixel(roundI(xc + r * cos(t)), roundI(yc + r * sin(t)), color);
    }
}

int main() {
    int cx, cy, r, gd, gm;

    cx = askInt("Centre x", 320);
    cy = askInt("Centre y", 220);
    r  = askInt("Radius", 70);
    if (r < 1) r = 1;

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    circleSymmetric(cx - 200, cy, r, YELLOW);
    circlePolynomial(cx, cy, r, CYAN);
    circleTrig(cx + 200, cy, r, GREEN);

    setcolor(WHITE);
    text(15, 10, "Circle: three methods, same centre/radius");
    setcolor(YELLOW); text(cx - 260, cy + r + 16, "(a) 8-way symmetry");
    setcolor(CYAN);   text(cx - 50,  cy + r + 16, "(b) polynomial");
    setcolor(GREEN);  text(cx + 150, cy + r + 16, "(c) trigonometric");
    setcolor(WHITE);  text(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
