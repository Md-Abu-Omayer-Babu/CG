// Exp 05 - midpoint circle algorithm with initial decision parameter p = 1 - r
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

void midpointCircle(int xc, int yc, int r, int color) {
    int x = 0, y = r;
    int p = 1 - r;

    printf("\n  Midpoint circle: one octant (r = %d, p0 = 1 - r = %d)\n", r, p);
    printf("  ------------------------------------------\n");
    printf("   step    x    y    p      next p\n");
    printf("  ------------------------------------------\n");

    int step = 0;
    while (x <= y) {
        int old = p;
        plot8(xc, yc, x, y, color);

        if (p < 0) p += 2 * x + 3;
        else       { p += 2 * (x - y) + 5; y--; }

        printf("   %4d %4d %4d %5d %8d\n", step++, x, y, old, p);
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

    midpointCircle(cx, cy, r, YELLOW);

    setcolor(WHITE);
    outtextxy(15, 10, "Midpoint circle: p = 1 - r");
    outtextxy(15, 28, "One octant lists (x, y, p) on the console");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
