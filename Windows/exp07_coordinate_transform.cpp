// Exp 07 - coordinate transformation of a point P(x,y):
//          the coordinate axes are (a) translated, (b) rotated and
//          (c) scaled by user-given values.
//
// A coordinate transformation is the inverse of the corresponding object
// transformation.  The program computes the new coordinates and then applies
// the inverse object transformation to prove that the original point returns.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

#define PI 3.14159265358979
#define EPS 1e-9

struct Pt { double x, y; };
struct Mat3 { double m[3][3]; };

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

Mat3 identity() {
    Mat3 r = {{{1,0,0},{0,1,0},{0,0,1}}};
    return r;
}

Mat3 mul(const Mat3& a, const Mat3& b) {
    Mat3 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            r.m[i][j] = 0;
            for (int k = 0; k < 3; k++) r.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    return r;
}

Pt applyMat(const Mat3& a, Pt p) {
    Pt q;
    q.x = a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2];
    q.y = a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2];
    return q;
}

Mat3 translation(double tx, double ty) {
    Mat3 r = identity();
    r.m[0][2] = tx;
    r.m[1][2] = ty;
    return r;
}

Mat3 rotation(double deg) {
    double a = deg * PI / 180.0;
    double c = cos(a), s = sin(a);
    Mat3 r = identity();
    r.m[0][0] =  c; r.m[0][1] = -s;
    r.m[1][0] =  s; r.m[1][1] =  c;
    return r;
}

Mat3 scaling(double sx, double sy) {
    Mat3 r = identity();
    r.m[0][0] = sx;
    r.m[1][1] = sy;
    return r;
}

void drawPoint(double x, double y, int color) {
    setcolor(color);
    circle(320 + (int)lround(x), 240 - (int)lround(y), 5);
}

void drawAxes(int ox, int oy, int color) {
    setcolor(color);
    line(ox - 300, oy, ox + 300, oy);
    line(ox, oy - 220, ox, oy + 220);
}

int main() {
    double x = ask("Point x", 120);
    double y = ask("Point y",  80);
    double tx = ask("Axes translation tx", 100);
    double ty = ask("Axes translation ty",  60);
    double ang = ask("Axes rotation angle (degrees)", 30);
    double sx = ask("Axes scale sx", 1.5);
    double sy = ask("Axes scale sy", 1.5);

    if (fabs(sx) < EPS) sx = 1;
    if (fabs(sy) < EPS) sy = 1;

    Pt P = {x, y};

    // (a) Axes translated by (tx,ty): subtract the translation.
    Pt a = applyMat(translation(-tx, -ty), P);
    Pt aCheck = applyMat(translation(tx, ty), a);

    // (b) Axes rotated by A: multiply by R(-A).
    Pt b = applyMat(rotation(-ang), P);
    Pt bCheck = applyMat(rotation(ang), b);

    // (c) Axes scaled by (sx,sy): divide the coordinates.
    Pt c = applyMat(scaling(1.0 / sx, 1.0 / sy), P);
    Pt cCheck = applyMat(scaling(sx, sy), c);

    printf("\nOriginal point P = (%.3f, %.3f)\n\n", P.x, P.y);

    printf("(a) Axes translated by (%g, %g):\n", tx, ty);
    printf("    P' = P - T = (%.3f, %.3f)\n", a.x, a.y);
    printf("    inverse object translation: (%.3f, %.3f)  %s\n\n",
           aCheck.x, aCheck.y,
           (fabs(aCheck.x - P.x) < EPS && fabs(aCheck.y - P.y) < EPS) ? "OK" : "FAIL");

    printf("(b) Axes rotated by %g degrees:\n", ang);
    printf("    P' = R(-A) P = (%.3f, %.3f)\n", b.x, b.y);
    printf("    inverse object rotation:   (%.3f, %.3f)  %s\n\n",
           bCheck.x, bCheck.y,
           (fabs(bCheck.x - P.x) < EPS && fabs(bCheck.y - P.y) < EPS) ? "OK" : "FAIL");

    printf("(c) Axes scaled by (%g, %g):\n", sx, sy);
    printf("    P' = S(1/sx, 1/sy) P = (%.3f, %.3f)\n", c.x, c.y);
    printf("    inverse object scaling:  (%.3f, %.3f)  %s\n\n",
           cCheck.x, cCheck.y,
           (fabs(cCheck.x - P.x) < EPS && fabs(cCheck.y - P.y) < EPS) ? "OK" : "FAIL");

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Original axes and the fixed point P.
    drawAxes(320, 240, DARKGRAY);
    drawPoint(x, y, WHITE);

    // (a) translated axes: origin moves to (tx,ty).
    drawAxes(320 + (int)lround(tx), 240 - (int)lround(ty), YELLOW);

    // (b) rotated axes: two lines at angle A and A+90 through the origin.
    setcolor(CYAN);
    for (int k = 0; k < 2; k++) {
        double a2 = (ang + 90.0 * k) * PI / 180.0;
        int ex = (int)lround(300 * cos(a2));
        int ey = (int)lround(300 * sin(a2));
        line(320 - ex, 240 + ey, 320 + ex, 240 - ey);
    }

    // (c) scaled axes: draw ticks at the scaled unit spacing.
    setcolor(GREEN);
    for (int k = -8; k <= 8; k++) {
        if (k == 0) continue;
        int px = 320 + (int)lround(k * 25 * sx);
        int py = 240 - (int)lround(k * 25 * sy);
        if (px > 0 && px < 640) line(px, 236, px, 244);
        if (py > 0 && py < 480) line(316, py, 324, py);
    }

    setcolor(WHITE);
    outtextxy(10, 8,  "WHITE point P (fixed)");
    setcolor(DARKGRAY); outtextxy(10, 26, "GRAY original axes");
    setcolor(YELLOW);   outtextxy(10, 44, "YELLOW translated axes");
    setcolor(CYAN);     outtextxy(10, 62, "CYAN rotated axes");
    setcolor(GREEN);    outtextxy(10, 80, "GREEN scaled axes (ticks)");
    setcolor(WHITE);    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
