// Exp 04 - Bresenham circle algorithm with initial decision parameter
//          d = 3 - 2r.
//
// The points of one octant (x <= y) are listed on the console together with
// the decision parameter; the other seven octants are obtained by symmetry.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

void bresenhamCircle(int xc, int yc, int r, int color) {
    int x = 0, y = r;
    int d = 3 - 2 * r;

    printf("\n  Bresenham circle: one octant (r = %d, d0 = 3 - 2r = %d)\n", r, d);
    printf("  ------------------------------------------\n");
    printf("   step    x    y    d      next d\n");
    printf("  ------------------------------------------\n");

    int step = 0;
    while (x <= y) {
        int old = d;
        plot8(xc, yc, x, y, color);

        if (d < 0) d += 4 * x + 6;
        else       { d += 4 * (x - y) + 10; y--; }

        printf("   %4d %4d %4d %5d %8d\n", step++, x, y, old, d);
        x++;
    }
}

int main() {
    int cx = (int)ask("Centre x", 320);
    int cy = (int)ask("Centre y", 240);
    int r  = (int)ask("Radius",   140);
    if (r < 1) r = 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    bresenhamCircle(cx, cy, r, YELLOW);

    setcolor(WHITE);
    outtextxy(15, 10, "Bresenham circle: d = 3 - 2r");
    outtextxy(15, 28, "One octant lists (x, y, d) on the console");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
