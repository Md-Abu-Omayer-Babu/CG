/* Exp 07 - coordinate transformation of a point P(x,y): axes are
 *          translated, rotated and scaled.  Each result is verified with
 *          the inverse object transformation.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979
#define EPS 1e-9

struct Pt { double x, y; };
struct Mat3 { double m[3][3]; };

static int roundI(double v) {
    return (int)floor(v + 0.5);
}

static double ask(const char *label, double def) {
    char buf[80];
    printf("%s [%g]: ", label, def);
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return def;
    if (buf[0] == '\0' || buf[0] == '\n') return def;
    return atof(buf);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

Mat3 identity() {
    Mat3 r;
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            r.m[i][j] = (i == j) ? 1.0 : 0.0;
    return r;
}

Pt applyMat(const Mat3 &a, Pt p) {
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
    double a, c, s;
    Mat3 r = identity();
    a = deg * PI / 180.0;
    c = cos(a);
    s = sin(a);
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
    circle(320 + roundI(x), 240 - roundI(y), 5);
}

void drawAxes(int ox, int oy, int color) {
    setcolor(color);
    line(ox - 300, oy, ox + 300, oy);
    line(ox, oy - 220, ox, oy + 220);
}

int main() {
    double x, y, tx, ty, ang, sx, sy;
    double a2, ex, ey;
    int k, px, py, gd, gm;
    Pt P, a, b, c, aCheck, bCheck, cCheck;

    x = ask("Point x", 120);
    y = ask("Point y", 80);
    tx = ask("Axes translation tx", 100);
    ty = ask("Axes translation ty", 60);
    ang = ask("Axes rotation angle (degrees)", 30);
    sx = ask("Axes scale sx", 1.5);
    sy = ask("Axes scale sy", 1.5);

    if (fabs(sx) < EPS) sx = 1;
    if (fabs(sy) < EPS) sy = 1;

    P.x = x; P.y = y;

    a = applyMat(translation(-tx, -ty), P);
    aCheck = applyMat(translation(tx, ty), a);

    b = applyMat(rotation(-ang), P);
    bCheck = applyMat(rotation(ang), b);

    c = applyMat(scaling(1.0 / sx, 1.0 / sy), P);
    cCheck = applyMat(scaling(sx, sy), c);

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

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawAxes(320, 240, DARKGRAY);
    drawPoint(x, y, WHITE);

    drawAxes(320 + roundI(tx), 240 - roundI(ty), YELLOW);

    setcolor(CYAN);
    for (k = 0; k < 2; k++) {
        a2 = (ang + 90.0 * k) * PI / 180.0;
        ex = 300 * cos(a2);
        ey = 300 * sin(a2);
        line(320 - roundI(ex), 240 + roundI(ey),
             320 + roundI(ex), 240 - roundI(ey));
    }

    setcolor(GREEN);
    for (k = -8; k <= 8; k++) {
        if (k == 0) continue;
        px = 320 + roundI(k * 25 * sx);
        py = 240 - roundI(k * 25 * sy);
        if (px > 0 && px < 640) line(px, 236, px, 244);
        if (py > 0 && py < 480) line(316, py, 324, py);
    }

    setcolor(WHITE);    text(10, 8,  "WHITE point P (fixed)");
    setcolor(DARKGRAY); text(10, 26, "GRAY original axes");
    setcolor(YELLOW);   text(10, 44, "YELLOW translated axes");
    setcolor(CYAN);     text(10, 62, "CYAN rotated axes");
    setcolor(GREEN);    text(10, 80, "GREEN scaled axes (ticks)");
    setcolor(WHITE);    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
