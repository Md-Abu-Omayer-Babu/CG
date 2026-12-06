// Exp 13 - cubic Bezier curve from the Bernstein blending functions
//
// B0 = (1-t)^3, B1 = 3(1-t)^2 t, B2 = 3(1-t)t^2, B3 = t^3
// P(t) = B0*P0 + B1*P1 + B2*P2 + B3*P3
//
// The four blending functions are plotted in the lower panel.  One control
// point is then moved and the new curve is drawn on top of the old one so
// the effect is visible.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct Pt { double x, y; };

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

Pt bezier(const Pt p[4], double t) {
    double u = 1 - t;
    double b0 = u * u * u;
    double b1 = 3 * u * u * t;
    double b2 = 3 * u * t * t;
    double b3 = t * t * t;
    Pt q;
    q.x = b0 * p[0].x + b1 * p[1].x + b2 * p[2].x + b3 * p[3].x;
    q.y = b0 * p[0].y + b1 * p[1].y + b2 * p[2].y + b3 * p[3].y;
    return q;
}

void drawCurve(const Pt p[4], int color) {
    setcolor(color);
    Pt prev = bezier(p, 0);
    for (double t = 0.001; t <= 1.0; t += 0.001) {
        Pt q = bezier(p, t);
        line((int)lround(prev.x), (int)lround(prev.y),
             (int)lround(q.x), (int)lround(q.y));
        prev = q;
    }
}

void drawControlPolygon(const Pt p[4], int color) {
    setcolor(color);
    for (int i = 0; i < 3; i++)
        line((int)lround(p[i].x), (int)lround(p[i].y),
             (int)lround(p[i + 1].x), (int)lround(p[i + 1].y));
}

int main() {
    Pt p[4] = {{80, 280}, {180, 80}, {460, 80}, {560, 280}};

    printf("Control points (x y).  Press Enter to keep a default.\n");
    for (int i = 0; i < 4; i++) {
        char label[32];
        snprintf(label, sizeof(label), "  P%d x", i + 1);
        p[i].x = ask(label, p[i].x);
        snprintf(label, sizeof(label), "  P%d y", i + 1);
        p[i].y = ask(label, p[i].y);
    }

    int move = (int)ask("Control point to move (1-4)", 2);
    if (move < 1 || move > 4) move = 2;
    double mx = ask("New x", 250);
    double my = ask("New y", 200);

    Pt q[4];
    for (int i = 0; i < 4; i++) q[i] = p[i];
    q[move - 1].x = mx;
    q[move - 1].y = my;

    printf("\nBernstein blending functions:\n");
    printf("   t      B0       B1       B2       B3      sum\n");
    for (int k = 0; k <= 4; k++) {
        double t = k / 4.0, u = 1 - t;
        double b0 = u * u * u, b1 = 3 * u * u * t;
        double b2 = 3 * u * t * t, b3 = t * t * t;
        printf("  %.2f  %7.4f  %7.4f  %7.4f  %7.4f  %7.4f\n",
               t, b0, b1, b2, b3, b0 + b1 + b2 + b3);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // --- main curve area -------------------------------------------------
    drawControlPolygon(p, DARKGRAY);
    drawCurve(p, YELLOW);

    setcolor(WHITE);
    for (int i = 0; i < 4; i++)
        circle((int)lround(p[i].x), (int)lround(p[i].y), 4);

    drawControlPolygon(q, BROWN);
    drawCurve(q, CYAN);

    setcolor(MAGENTA);
    circle((int)lround(mx), (int)lround(my), 6);

    // Show the movement of the control point.
    setcolor(LIGHTRED);
    line((int)lround(p[move - 1].x), (int)lround(p[move - 1].y),
         (int)lround(mx), (int)lround(my));

    // --- blending-function panel -----------------------------------------
    int ax = 60, ay = 445, aw = 540, ah = 90;   // graph origin / size
    setcolor(DARKGRAY);
    line(ax, ay, ax + aw, ay);                  // t axis
    line(ax, ay, ax, ay - ah);                   // B axis
    outtextxy(ax + aw - 10, ay + 4, "t");
    outtextxy(ax - 30, ay - ah - 4, "B");

    for (int k = 0; k <= 4; k++) {
        int tx = ax + aw * k / 4;
        line(tx, ay - 3, tx, ay + 3);
        char s[16];
        snprintf(s, sizeof(s), "%.2g", k / 4.0);
        outtextxy(tx - 8, ay + 6, s);
    }

    int colors[4] = {RED, GREEN, CYAN, MAGENTA};
    for (int k = 0; k < 4; k++) {
        Pt prev = {0, 0};
        for (int i = 0; i <= 500; i++) {
            double t = i / 500.0, u = 1 - t;
            double b;
            if (k == 0) b = u * u * u;
            else if (k == 1) b = 3 * u * u * t;
            else if (k == 2) b = 3 * u * t * t;
            else b = t * t * t;
            Pt cur = {ax + aw * t, ay - ah * b};
            if (i > 0) line((int)lround(prev.x), (int)lround(prev.y),
                            (int)lround(cur.x), (int)lround(cur.y));
            prev = cur;
        }
        char label[8];
        snprintf(label, sizeof(label), "B%d", k);
        setcolor(colors[k]);
        outtextxy(ax + aw + 6, ay - ah + k * 16, label);
    }

    setcolor(YELLOW);  outtextxy(10, 8,  "YELLOW original curve");
    setcolor(CYAN);    outtextxy(10, 26, "CYAN   curve after moving one point");
    setcolor(WHITE);   outtextxy(10, 44, "Lower panel: B0..B3 blending functions");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
