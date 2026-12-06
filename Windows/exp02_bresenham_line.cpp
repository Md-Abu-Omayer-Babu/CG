// Exp 02 - Bresenham line algorithm for all octants (integer arithmetic only)
//
// The decision variable is kept as  err = dx - dy  and the double of it is
// tested at every step.  The table printed on the console shows the decision
// parameter after every pixel, as the question asks.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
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

// General Bresenham line.  Every value used is an integer.
void bresenham(int x1, int y1, int x2, int y2, int color, bool printTable) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    int step = 0;

    if (printTable) {
        printf("\n  step    x    y    err    2*err\n");
        printf("  ------------------------------------\n");
    }

    while (true) {
        putpixel(x1, y1, color);
        if (printTable) {
            printf("  %4d %4d %4d %6d %6d\n",
                   step, x1, y1, err, 2 * err);
        }

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
        step++;
    }
}

int main() {
    int x1 = (int)ask("Start x", 80);
    int y1 = (int)ask("Start y", 380);
    int x2 = (int)ask("End x",   560);
    int y2 = (int)ask("End y",   120);

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Main user line, with its full decision-parameter table.
    bresenham(x1, y1, x2, y2, YELLOW, true);

    // A fan of short lines from the centre demonstrates all eight octants.
    int cx = 320, cy = 240, r = 120;
    for (int k = 0; k < 8; k++) {
        double a = k * 45.0 * 3.14159265 / 180.0;
        int ex = cx + (int)lround(r * cos(a));
        int ey = cy + (int)lround(r * sin(a));
        bresenham(cx, cy, ex, ey, DARKGRAY, false);
    }

    setcolor(WHITE);
    outtextxy(15, 10, "Bresenham line - all octants (integer only)");
    outtextxy(15, 28, "Decision parameter table printed on the console");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
