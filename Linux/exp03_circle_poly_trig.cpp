/*
 * Experiment 03 : Circle using symmetry, the second-order polynomial
 *                 x^2 + y^2 = r^2  =>  y = sqrt(r^2 - x^2),
 *                 and the trigonometric method x = r cos(t), y = r sin(t).
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>

#define PI 3.14159265358979

/* 8-way symmetry: one computed point gives seven more */
void plot8(int xc, int yc, int x, int y, int c) {
    putpixel(xc + x, yc + y, c); putpixel(xc - x, yc + y, c);
    putpixel(xc + x, yc - y, c); putpixel(xc - x, yc - y, c);
    putpixel(xc + y, yc + x, c); putpixel(xc - y, yc + x, c);
    putpixel(xc + y, yc - x, c); putpixel(xc - y, yc - x, c);
}

/* Symmetry + second-order polynomial (one octant computed) */
void circlePolySym(int xc, int yc, int r, int c) {
    for (int x = 0; x <= r; x++) {
        int y = (int)(sqrt((double)r * r - x * x) + 0.5);
        plot8(xc, yc, x, y, c);
    }
}

/* Direct polynomial: compute +y and -y for every x */
void circlePolyDirect(int xc, int yc, int r, int c) {
    for (int x = -r; x <= r; x++) {
        int y = (int)(sqrt((double)r * r - x * x) + 0.5);
        putpixel(xc + x, yc + y, c);
        putpixel(xc + x, yc - y, c);
    }
}

/* Trigonometric method */
void circleTrig(int xc, int yc, int r, int c) {
    for (double a = 0; a < 360; a += 0.5) {
        double t = a * PI / 180.0;
        putpixel((int)(xc + r * cos(t) + 0.5),
                 (int)(yc + r * sin(t) + 0.5), c);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    circlePolySym(110, 220, 75, YELLOW);
    circlePolyDirect(320, 220, 75, CYAN);
    circleTrig(530, 220, 75, GREEN);

    setcolor(WHITE);
    outtextxy(20, 20, "Circle: symmetry + polynomial (yellow)");
    setcolor(YELLOW); outtextxy(47, 330, "Symmetry + polynomial");
    setcolor(CYAN);   outtextxy(269, 330, "Direct polynomial");
    setcolor(GREEN);  outtextxy(491, 330, "Trigonometric");
    setcolor(WHITE);  outtextxy(20, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
