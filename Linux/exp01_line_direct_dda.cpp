#define NOMINMAX   // keep windows.h from defining min/max macros
// Exp 01 - line by the direct equation y = mx + c and by the DDA algorithm
//
// The direct method must loop over x when |m| <= 1 and over y when |m| > 1,
// otherwise a steep line gets gaps.  Three test cases are drawn: one with
// m < 1, one with m > 1 and one with m < 0.  For each case the direct line
// and the DDA line are drawn slightly offset so both can be compared.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// Prompt for a value; an empty line (or end of input) keeps the default.
static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

// y = mx + c.  Loop over x for a shallow line, over y for a steep line.
void directLine(int x1, int y1, int x2, int y2, int color) {
    if (x1 == x2) {                              // vertical line
        for (int y = min(y1, y2); y <= max(y1, y2); y++) putpixel(x1, y, color);
        return;
    }

    double m = (double)(y2 - y1) / (x2 - x1);
    double c = y1 - m * x1;

    if (fabs(m) <= 1.0) {
        for (int x = min(x1, x2); x <= max(x1, x2); x++) {
            int y = (int)lround(m * x + c);
            putpixel(x, y, color);
        }
    } else {
        for (int y = min(y1, y2); y <= max(y1, y2); y++) {
            int x = (int)lround((y - c) / m);
            putpixel(x, y, color);
        }
    }
}

// DDA: step along the longer axis and add the fractional increments.
void ddaLine(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1, dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));
    if (steps == 0) { putpixel(x1, y1, color); return; }

    double x = x1, y = y1;
    double xInc = (double)dx / steps;
    double yInc = (double)dy / steps;

    for (int i = 0; i <= steps; i++) {
        putpixel((int)lround(x), (int)lround(y), color);
        x += xInc;
        y += yInc;
    }
}

struct Line { int x1, y1, x2, y2; const char* name; };

int main() {
    // Three slopes: 0 < m < 1, m > 1, and m < 0.
    Line demo[3] = {
        { 60, 120, 580, 380, "m = 0.5  (|m| < 1)"},
        { 80,  60, 220, 440, "m = 2.71 (|m| > 1)"},
        { 60, 420, 580, 120, "m = -0.58 (m < 0)"}
    };

    // Ask for all three lines; Enter keeps the built-in slope examples.
    for (int i = 0; i < 3; i++) {
        printf("Line %d: %s\n", i + 1, demo[i].name);
        char label[32];
        snprintf(label, sizeof(label), "  x1"); demo[i].x1 = (int)ask(label, demo[i].x1);
        snprintf(label, sizeof(label), "  y1"); demo[i].y1 = (int)ask(label, demo[i].y1);
        snprintf(label, sizeof(label), "  x2"); demo[i].x2 = (int)ask(label, demo[i].x2);
        snprintf(label, sizeof(label), "  y2"); demo[i].y2 = (int)ask(label, demo[i].y2);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    for (int i = 0; i < 3; i++) {
        Line& L = demo[i];
        double m = (L.x2 == L.x1) ? 1e99 : (double)(L.y2 - L.y1) / (L.x2 - L.x1);

        // Direct line (yellow) and DDA line (cyan), offset by 5 pixels.
        directLine(L.x1, L.y1, L.x2, L.y2, YELLOW);
        ddaLine(L.x1, L.y1 + 5, L.x2, L.y2 + 5, CYAN);

        printf("%-26s  (%d,%d) -> (%d,%d)   m = %.3f\n",
               L.name, L.x1, L.y1, L.x2, L.y2, m);
    }

    setcolor(YELLOW); outtextxy(20, 10, "Direct: y = mx + c");
    setcolor(CYAN);   outtextxy(20, 28, "DDA (offset 5 px)");
    setcolor(WHITE);  outtextxy(20, 450, "3 slopes: m<1, m>1, m<0   Press any key...");

    getch();
    closegraph();
    return 0;
}
