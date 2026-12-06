// Exp 10 - Liang-Barsky parametric line clipping
//
// For every boundary the test is p*u <= q.  The program prints the four
// p and q values, the final u1 and u2, and the clipped endpoints.  It also
// counts the work done by Liang-Barsky and by Cohen-Sutherland so the two
// methods can be compared on the same lines.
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

/* ---------------------------------------------------- Liang-Barsky --- */
int lbTests = 0, lbDivs = 0;

bool clipTest(double p, double q, double& u1, double& u2) {
    lbTests++;
    if (fabs(p) < 1e-9) return q >= 0;       // parallel to this boundary
    double r = q / p;
    lbDivs++;
    if (p < 0) {                             // entering
        if (r > u2) return false;
        if (r > u1) u1 = r;
    } else {                                 // leaving
        if (r < u1) return false;
        if (r < u2) u2 = r;
    }
    return true;
}

bool liangBarsky(double x1, double y1, double x2, double y2,
                 double& ax, double& ay, double& bx, double& by) {
    double dx = x2 - x1, dy = y2 - y1;
    double u1 = 0, u2 = 1;

    double p[4] = {-dx, dx, -dy, dy};
    double q[4] = {x1 - xmin, xmax - x1, y1 - ymin, ymax - y1};
    const char* edge[4] = {"left", "right", "bottom", "top"};

    printf("    edge       p          q\n");
    for (int i = 0; i < 4; i++)
        printf("    %-7s %9.2f  %9.2f\n", edge[i], p[i], q[i]);

    bool ok = clipTest(p[0], q[0], u1, u2) &&
              clipTest(p[1], q[1], u1, u2) &&
              clipTest(p[2], q[2], u1, u2) &&
              clipTest(p[3], q[3], u1, u2);

    printf("    u1 = %.4f   u2 = %.4f   -> %s\n",
           u1, u2, ok ? "accepted" : "rejected");
    if (!ok || u1 > u2) return false;

    ax = x1 + u1 * dx; ay = y1 + u1 * dy;
    bx = x1 + u2 * dx; by = y1 + u2 * dy;
    return true;
}

/* ----------------------------------------------- Cohen-Sutherland --- */
int csIters = 0, csDivs = 0;

int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin)      code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin)      code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

bool cohenSutherland(double& x1, double& y1, double& x2, double& y2) {
    int c1 = outcode(x1, y1), c2 = outcode(x2, y2);
    while (true) {
        if ((c1 | c2) == 0) return true;
        if ((c1 & c2) != 0) return false;

        int c = c1 ? c1 : c2;
        double x = 0, y = 0;
        csIters++;
        csDivs++;

        if (c & TOP) {
            y = ymin; x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
        } else if (c & BOTTOM) {
            y = ymax; x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
        } else if (c & RIGHT) {
            x = xmax; y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
        } else {
            x = xmin; y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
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
        { 60,  60, 580, 440},
        { 60, 200, 580, 200},
        {300,  40, 300, 440},
        {180, 150, 450, 330},
        { 40,  40,  90,  80}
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

    setcolor(YELLOW);

    printf("\n  ===== Liang-Barsky =====\n");
    for (int i = 0; i < n; i++) {
        double x1 = lines[i][0], y1 = lines[i][1];
        double x2 = lines[i][2], y2 = lines[i][3];
        double ax = 0, ay = 0, bx = 0, by = 0;

        printf("  line %d: (%.1f,%.1f)-(%.1f,%.1f)\n", i + 1, x1, y1, x2, y2);
        if (liangBarsky(x1, y1, x2, y2, ax, ay, bx, by)) {
            line((int)lround(ax), (int)lround(ay),
                 (int)lround(bx), (int)lround(by));
            printf("    clipped -> (%.1f,%.1f)-(%.1f,%.1f)\n", ax, ay, bx, by);
        }
    }

    printf("\n  ===== Cohen-Sutherland (same lines, count only) =====\n");
    for (int i = 0; i < n; i++) {
        double ax = lines[i][0], ay = lines[i][1];
        double bx = lines[i][2], by = lines[i][3];
        bool keep = cohenSutherland(ax, ay, bx, by);
        printf("  line %d: %s\n", i + 1, keep ? "accepted/clipped" : "rejected");
    }

    printf("\n  ===== computation comparison =====\n");
    printf("  Liang-Barsky     : %d p/q tests, %d divisions\n", lbTests, lbDivs);
    printf("  Cohen-Sutherland : %d iterations, %d divisions\n", csIters, csDivs);
    printf("  (Liang-Barsky uses a fixed four tests per line; Cohen-Sutherland\n");
    printf("   repeats until both outcodes are zero.)\n");

    setcolor(WHITE);
    outtextxy(10, 8, "Liang-Barsky: GRAY original, YELLOW clipped");
    outtextxy(10, 26, "p/q values and comparison printed on the console");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
