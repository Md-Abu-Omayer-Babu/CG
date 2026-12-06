// Exp 03 - circle by (a) eight-way symmetry, (b) the second-order polynomial
//          x^2 + y^2 = r^2, and (c) the trigonometric equations
//
// The same user-given radius is drawn by all three methods.  The centres are
// shifted horizontally only so the three results can be compared on screen.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

#define PI 3.14159265358979

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

// Plot the eight symmetric points of one point (x, y).
void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

// (a) Compute one octant, then use eight-way symmetry for the rest.
void circleSymmetric(int xc, int yc, int r, int color) {
    int end = (int)(r / sqrt(2.0));          // 45 degrees
    for (int x = 0; x <= end; x++) {
        int y = (int)lround(sqrt((double)r * r - (double)x * x));
        plot8(xc, yc, x, y, color);
    }
}

// (b) Second-order polynomial: y = sqrt(r^2 - x^2), evaluated for every x.
void circlePolynomial(int xc, int yc, int r, int color) {
    for (int x = -r; x <= r; x++) {
        int y = (int)lround(sqrt((double)r * r - (double)x * x));
        putpixel(xc + x, yc + y, color);
        putpixel(xc + x, yc - y, color);
    }
}

// (c) Trigonometric: x = r cos(t), y = r sin(t).
void circleTrig(int xc, int yc, int r, int color) {
    for (double deg = 0; deg < 360.0; deg += 0.25) {
        double t = deg * PI / 180.0;
        putpixel((int)lround(xc + r * cos(t)),
                 (int)lround(yc + r * sin(t)), color);
    }
}

int main() {
    int cx = (int)ask("Centre x", 320);
    int cy = (int)ask("Centre y", 220);
    int r  = (int)ask("Radius",   70);
    if (r < 1) r = 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Display offsets only; the radius and the y-coordinate are the same.
    circleSymmetric (cx - 200, cy, r, YELLOW);
    circlePolynomial(cx,       cy, r, CYAN);
    circleTrig      (cx + 200, cy, r, GREEN);

    setcolor(WHITE);
    outtextxy(15, 10, "Circle: three methods, same centre/radius");
    setcolor(YELLOW); outtextxy(cx - 260, cy + r + 16, "(a) 8-way symmetry");
    setcolor(CYAN);   outtextxy(cx -  50, cy + r + 16, "(b) polynomial");
    setcolor(GREEN);  outtextxy(cx + 150, cy + r + 16, "(c) trigonometric");
    setcolor(WHITE);  outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
