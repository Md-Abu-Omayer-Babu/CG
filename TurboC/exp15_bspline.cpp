/* Exp 15 - B-spline curve of arbitrary order using the Cox-de Boor recursion.
 *
 *   N(i,1)(u) = 1 if t[i] <= u < t[i+1], else 0
 *   N(i,k)(u) = (u-t[i])/(t[i+k-1]-t[i]) * N(i,k-1)(u)
 *             + (t[i+k]-u)/(t[i+k]-t[i+1]) * N(i+1,k-1)(u)
 *
 * A uniform knot vector t[i] = i is used.  Two orders are compared.
 *
 * Turbo C++ 3.00 version.  Fixed-size arrays, no STL.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXP 20
#define MAXKNOT 40

struct Pt { double x, y; };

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

static int askInt(const char *label, int def) {
    return (int)ask(label, (double)def);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

double N(int i, int k, double u, double t[]) {
    double left, right, d1, d2;

    if (k == 1)
        return (u >= t[i] && u < t[i + 1]) ? 1.0 : 0.0;

    left = 0;
    right = 0;
    d1 = t[i + k - 1] - t[i];
    d2 = t[i + k] - t[i + 1];

    if (d1 > 0) left  = (u - t[i]) / d1 * N(i, k - 1, u, t);
    if (d2 > 0) right = (t[i + k] - u) / d2 * N(i + 1, k - 1, u, t);
    return left + right;
}

Pt splinePoint(double u, int k, Pt p[], int np, double t[]) {
    Pt q;
    int i;
    double b;

    q.x = 0; q.y = 0;
    for (i = 0; i < np; i++) {
        b = N(i, k, u, t);
        q.x += b * p[i].x;
        q.y += b * p[i].y;
    }
    return q;
}

void drawCurve(int k, Pt p[], int np, double t[], int color) {
    double u0, u1, u;
    int s;
    Pt prev, cur;
    const int SAMPLES = 700;

    u0 = t[k - 1];
    u1 = t[np];

    setcolor(color);
    prev = splinePoint(u0, k, p, np, t);
    for (s = 1; s <= SAMPLES; s++) {
        u = u0 + (u1 - u0) * s / SAMPLES;
        if (s == SAMPLES) u = u1 - 1e-9;
        cur = splinePoint(u, k, p, np, t);
        line(roundI(prev.x), roundI(prev.y),
             roundI(cur.x), roundI(cur.y));
        prev = cur;
    }
}

int main() {
    Pt def[7], p[MAXP];
    double t[MAXKNOT], t2[MAXKNOT];
    int np, k, k2, tn, tn2, i, gd, gm;
    char label[40];

    def[0].x = 60;  def[0].y = 400;
    def[1].x = 140; def[1].y = 110;
    def[2].x = 260; def[2].y = 430;
    def[3].x = 360; def[3].y = 90;
    def[4].x = 480; def[4].y = 380;
    def[5].x = 560; def[5].y = 140;
    def[6].x = 610; def[6].y = 280;

    np = askInt("Number of control points", 7);
    if (np < 2) np = 2;
    if (np > MAXP) np = MAXP;

    printf("Control points (x y).  Enter keeps the default.\n");
    for (i = 0; i < np; i++) {
        if (i < 7) p[i] = def[i];
        else { p[i].x = 60 + 80 * i; p[i].y = 240; }
        sprintf(label, "  P%d x", i + 1); p[i].x = ask(label, p[i].x);
        sprintf(label, "  P%d y", i + 1); p[i].y = ask(label, p[i].y);
    }

    k = askInt("B-spline order k", 4);
    if (k < 2) k = 2;
    if (k > np) k = np;

    k2 = askInt("Comparison order k2", 3);
    if (k2 < 2) k2 = 2;
    if (k2 > np) k2 = np;

    tn = np + k;
    for (i = 0; i < tn; i++) t[i] = i;

    tn2 = np + k2;
    for (i = 0; i < tn2; i++) t2[i] = i;

    printf("\nControl points: %d\n", np);
    printf("Uniform knot vector for k  : ");
    for (i = 0; i < tn; i++) printf("%g ", t[i]);
    printf("\n");
    printf("Uniform knot vector for k2 : ");
    for (i = 0; i < tn2; i++) printf("%g ", t2[i]);
    printf("\n");
    printf("Order k = %d, parameter domain [%g, %g]\n",
           k, t[k - 1], t[np]);
    printf("Order k2 = %d, parameter domain [%g, %g]\n",
           k2, t2[k2 - 1], t2[np]);

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    setcolor(DARKGRAY);
    for (i = 0; i + 1 < np; i++)
        line(roundI(p[i].x), roundI(p[i].y),
             roundI(p[i + 1].x), roundI(p[i + 1].y));

    setcolor(WHITE);
    for (i = 0; i < np; i++)
        circle(roundI(p[i].x), roundI(p[i].y), 4);

    drawCurve(k, p, np, t, YELLOW);
    drawCurve(k2, p, np, t2, CYAN);

    setcolor(WHITE);
    text(10, 8, "B-spline by Cox-de Boor recursion (uniform knots)");
    setcolor(YELLOW);
    text(10, 26, "YELLOW: order k");
    setcolor(CYAN);
    text(10, 44, "CYAN: comparison order k2");
    setcolor(WHITE);
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
