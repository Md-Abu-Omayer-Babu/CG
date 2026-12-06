// Exp 09 - Cohen-Sutherland line clipping
//
// Four-bit region codes are assigned to both endpoints.  A line is
//   accepted  when both codes are 0000,
//   rejected  when the bitwise AND of the codes is non-zero,
//   partially clipped otherwise.
// Every line is classified and the clipped endpoints are printed.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;

int xmin = 140, ymin = 100, xmax = 500, ymax = 380;

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

string bin4(int c) {
    string b(4, '0');
    for (int i = 0; i < 4; i++) b[i] = (c & (1 << (3 - i))) ? '1' : '0';
    return b;
}

int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin)      code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin)      code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

// Clip one endpoint against the boundary named by its code.
bool clipSegment(double& x1, double& y1, double& x2, double& y2,
                 int& c1, int& c2) {
    while (true) {
        if ((c1 | c2) == 0) return true;          // accepted
        if ((c1 & c2) != 0) return false;         // rejected

        int c = c1 ? c1 : c2;                     // an outside endpoint
        double x = 0, y = 0;

        if (c & TOP) {
            y = ymin;
            x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
        } else if (c & BOTTOM) {
            y = ymax;
            x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
        } else if (c & RIGHT) {
            x = xmax;
            y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
        } else {                                  // LEFT
            x = xmin;
            y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
        }

        if (c == c1) { x1 = x; y1 = y; c1 = outcode(x1, y1); }
        else         { x2 = x; y2 = y; c2 = outcode(x2, y2); }
    }
}

int main() {
    printf("Clipping window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = (int)ask("xmin", xmin);
    ymin = (int)ask("ymin", ymin);
    xmax = (int)ask("xmax", xmax);
    ymax = (int)ask("ymax", ymax);

    const int MAXL = 20;
    double lines[MAXL][4] = {
        { 60,  60, 580, 440},       // diagonal through the window
        { 60, 200, 580, 200},       // horizontal
        {300,  40, 300, 440},       // vertical
        {180, 150, 450, 330},       // completely inside
        { 40,  40,  90,  80}        // completely outside
    };

    int n = (int)ask("Number of lines", 5);
    if (n < 0) n = 0;
    if (n > MAXL) n = MAXL;
    for (int i = 0; i < n; i++) {
        char label[48];
        if (i >= 5) { lines[i][0] = 60; lines[i][1] = 60;
                      lines[i][2] = 580; lines[i][3] = 440; }
        printf("Line %d\n", i + 1);
        snprintf(label, sizeof(label), "  x1"); lines[i][0] = ask(label, lines[i][0]);
        snprintf(label, sizeof(label), "  y1"); lines[i][1] = ask(label, lines[i][1]);
        snprintf(label, sizeof(label), "  x2"); lines[i][2] = ask(label, lines[i][2]);
        snprintf(label, sizeof(label), "  y2"); lines[i][3] = ask(label, lines[i][3]);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    setcolor(LIGHTGRAY);
    for (int i = 0; i < n; i++)
        line((int)lround(lines[i][0]), (int)lround(lines[i][1]),
             (int)lround(lines[i][2]), (int)lround(lines[i][3]));

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    printf("\n  Cohen-Sutherland classification\n");
    printf("  bits: LEFT=1 RIGHT=2 BOTTOM=4 TOP=8\n");
    printf("  ------------------------------------------------------------------\n");

    setcolor(YELLOW);
    for (int i = 0; i < n; i++) {
        double x1 = lines[i][0], y1 = lines[i][1];
        double x2 = lines[i][2], y2 = lines[i][3];
        int c1 = outcode(x1, y1);
        int c2 = outcode(x2, y2);

        const char* kind;
        if ((c1 | c2) == 0)      kind = "ACCEPTED";
        else if ((c1 & c2) != 0) kind = "REJECTED";
        else                     kind = "PARTIALLY CLIPPED";

        double ax = x1, ay = y1, bx = x2, by = y2;
        int ca = c1, cb = c2;
        bool keep = clipSegment(ax, ay, bx, by, ca, cb);

        string s1 = bin4(c1), s2 = bin4(c2);
        printf("  line %2d: (%6.1f,%6.1f)-(%6.1f,%6.1f)  c1=%s c2=%s  %s\n",
               i + 1, x1, y1, x2, y2, s1.c_str(), s2.c_str(), kind);

        if (keep) {
            line((int)lround(ax), (int)lround(ay),
                 (int)lround(bx), (int)lround(by));
            printf("            clipped -> (%6.1f,%6.1f)-(%6.1f,%6.1f)\n",
                   ax, ay, bx, by);
        } else {
            printf("            no visible part after clipping\n");
        }
    }

    setcolor(WHITE);
    outtextxy(10, 8, "Cohen-Sutherland: GRAY original, YELLOW clipped");
    outtextxy(10, 26, "Classification printed on the console");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
