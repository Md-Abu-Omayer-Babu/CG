// Exp 03 - circle by symmetry + polynomial, and by trigonometry
#include <graphics.h>
#include <conio.h>
#include <math.h>

#define PI 3.14159265

// One computed point gives all 8 symmetric points.
void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

// y = sqrt(r^2 - x^2), using 8-way symmetry.
void circleByPolynomial(int xc, int yc, int r, int color) {
    for (int x = 0; x <= r; x++) {
        int y = (int)(sqrt((double)r * r - x * x) + 0.5);
        plot8(xc, yc, x, y, color);
    }
}

// Same equation, but every x gives only the top and bottom point.
void circleDirect(int xc, int yc, int r, int color) {
    for (int x = -r; x <= r; x++) {
        int y = (int)(sqrt((double)r * r - x * x) + 0.5);
        putpixel(xc + x, yc + y, color);
        putpixel(xc + x, yc - y, color);
    }
}

// x = r cos(t), y = r sin(t)
void circleByTrig(int xc, int yc, int r, int color) {
    for (double a = 0; a < 360; a += 0.5) {
        double t = a * PI / 180.0;
        putpixel((int)(xc + r * cos(t) + 0.5),
                 (int)(yc + r * sin(t) + 0.5), color);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    circleByPolynomial(110, 220, 70, YELLOW);
    circleDirect(320, 220, 70, CYAN);
    circleByTrig(530, 220, 70, GREEN);

    outtextxy(20, 20, "Circle: three methods");
    setcolor(YELLOW); outtextxy(47, 320, "Polynomial + symmetry");
    setcolor(CYAN);   outtextxy(269, 320, "Direct polynomial");
    setcolor(GREEN);  outtextxy(491, 320, "Trigonometric");
    setcolor(WHITE);  outtextxy(20, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
