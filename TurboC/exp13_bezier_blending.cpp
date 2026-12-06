/* Exp 13 - cubic Bezier curve from Bernstein blending functions.
 *          Plots the four blending functions, then moves one control point
 *          and draws the new curve.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

Pt bezier(Pt p[], double t) {
    double u, b0, b1, b2, b3;
    Pt q;

    u = 1 - t;
    b0 = u * u * u;
    b1 = 3 * u * u * t;
    b2 = 3 * u * t * t;
    b3 = t * t * t;

    q.x = b0 * p[0].x + b1 * p[1].x + b2 * p[2].x + b3 * p[3].x;
    q.y = b0 * p[0].y + b1 * p[1].y + b2 * p[2].y + b3 * p[3].y;
    return q;
}

void drawCurve(Pt p[], int color) {
    double t;
    Pt prev, q;

    setcolor(color);
    prev = bezier(p, 0);
    for (t = 0.001; t <= 1.0; t += 0.001) {
        q = bezier(p, t);
        line(roundI(prev.x), roundI(prev.y), roundI(q.x), roundI(q.y));
        prev = q;
    }
}

void drawControlPolygon(Pt p[], int color) {
    int i;
    setcolor(color);
    for (i = 0; i < 3; i++)
        line(roundI(p[i].x), roundI(p[i].y),
             roundI(p[i + 1].x), roundI(p[i + 1].y));
}

int main() {
    Pt p[4], q[4], prev, cur;
    double mx, my, t, u, b;
    int i, move, k, gd, gm;
    int colors[4];
    int ax, ay, aw, ah, tx;
    char label[32], s[16];

    p[0].x = 80;  p[0].y = 280;
    p[1].x = 180; p[1].y = 80;
    p[2].x = 460; p[2].y = 80;
    p[3].x = 560; p[3].y = 280;

    printf("Control points (x y).  Enter keeps the default.\n");
    for (i = 0; i < 4; i++) {
        sprintf(label, "  P%d x", i + 1); p[i].x = ask(label, p[i].x);
        sprintf(label, "  P%d y", i + 1); p[i].y = ask(label, p[i].y);
    }

    move = askInt("Control point to move (1-4)", 2);
    if (move < 1 || move > 4) move = 2;
    mx = ask("New x", 250);
    my = ask("New y", 200);

    for (i = 0; i < 4; i++) q[i] = p[i];
    q[move - 1].x = mx;
    q[move - 1].y = my;

    printf("\nBernstein blending functions:\n");
    printf("   t      B0       B1       B2       B3      sum\n");
    for (k = 0; k <= 4; k++) {
        t = k / 4.0; u = 1 - t;
        b = u * u * u;
        printf("  %.2f  %7.4f  %7.4f  %7.4f  %7.4f  %7.4f\n",
               t, b, 3 * u * u * t, 3 * u * t * t, t * t * t,
               b + 3 * u * u * t + 3 * u * t * t + t * t * t);
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawControlPolygon(p, DARKGRAY);
    drawCurve(p, YELLOW);

    setcolor(WHITE);
    for (i = 0; i < 4; i++)
        circle(roundI(p[i].x), roundI(p[i].y), 4);

    drawControlPolygon(q, BROWN);
    drawCurve(q, CYAN);

    setcolor(MAGENTA);
    circle(roundI(mx), roundI(my), 6);

    setcolor(LIGHTRED);
    line(roundI(p[move - 1].x), roundI(p[move - 1].y),
         roundI(mx), roundI(my));

    /* Blending-function panel. */
    ax = 60; ay = 445; aw = 540; ah = 90;
    setcolor(DARKGRAY);
    line(ax, ay, ax + aw, ay);
    line(ax, ay, ax, ay - ah);
    text(ax + aw - 10, ay + 4, "t");
    text(ax - 30, ay - ah - 4, "B");

    for (k = 0; k <= 4; k++) {
        tx = ax + aw * k / 4;
        line(tx, ay - 3, tx, ay + 3);
        sprintf(s, "%.2g", k / 4.0);
        text(tx - 8, ay + 6, s);
    }

    colors[0] = RED; colors[1] = GREEN;
    colors[2] = CYAN; colors[3] = MAGENTA;

    for (k = 0; k < 4; k++) {
        prev.x = ax; prev.y = ay;
        for (i = 0; i <= 500; i++) {
            t = i / 500.0; u = 1 - t;
            if (k == 0)      b = u * u * u;
            else if (k == 1) b = 3 * u * u * t;
            else if (k == 2) b = 3 * u * t * t;
            else             b = t * t * t;
            cur.x = ax + aw * t;
            cur.y = ay - ah * b;
            if (i > 0)
                line(roundI(prev.x), roundI(prev.y),
                     roundI(cur.x), roundI(cur.y));
            prev = cur;
        }
        sprintf(label, "B%d", k);
        setcolor(colors[k]);
        text(ax + aw + 6, ay - ah + k * 16, label);
    }

    setcolor(YELLOW); text(10, 8,  "YELLOW original curve");
    setcolor(CYAN);   text(10, 26, "CYAN   curve after moving one point");
    setcolor(WHITE);  text(10, 44, "Lower panel: B0..B3 blending functions");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
