// Exp 15 - B-spline curve of arbitrary order using the Cox-de Boor recursion
//
//   N(i,1)(u) = 1 if t[i] <= u < t[i+1], else 0
//   N(i,k)(u) = (u - t[i]) / (t[i+k-1] - t[i]) * N(i,k-1)(u)
//             + (t[i+k] - u) / (t[i+k] - t[i+1]) * N(i+1,k-1)(u)
//
// A uniform knot vector t[i] = i is used.  The curve of order k is drawn in
// yellow and the curve of a second order k2 in cyan for the same points.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <vector>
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

// Cox-de Boor basis function N(i,k)(u).
double N(int i, int k, double u, const vector<double>& t) {
    if (k == 1)
        return (u >= t[i] && u < t[i + 1]) ? 1.0 : 0.0;

    double left = 0, right = 0;
    double d1 = t[i + k - 1] - t[i];
    double d2 = t[i + k] - t[i + 1];

    if (d1 > 0) left  = (u - t[i])       / d1 * N(i,     k - 1, u, t);
    if (d2 > 0) right = (t[i + k] - u)   / d2 * N(i + 1, k - 1, u, t);
    return left + right;
}

Pt splinePoint(double u, int k, const vector<Pt>& p, const vector<double>& t) {
    Pt q = {0, 0};
    for (int i = 0; i < (int)p.size(); i++) {
        double b = N(i, k, u, t);
        q.x += b * p[i].x;
        q.y += b * p[i].y;
    }
    return q;
}

void drawCurve(int k, const vector<Pt>& p, const vector<double>& t,
               int color) {
    int P = (int)p.size();
    double u0 = t[k - 1];
    double u1 = t[P];
    const int SAMPLES = 700;

    setcolor(color);
    Pt prev = splinePoint(u0, k, p, t);
    for (int s = 1; s <= SAMPLES; s++) {
        double u = u0 + (u1 - u0) * s / SAMPLES;
        if (s == SAMPLES) u = u1 - 1e-9;      // avoid the empty right end
        Pt cur = splinePoint(u, k, p, t);
        line((int)lround(prev.x), (int)lround(prev.y),
             (int)lround(cur.x), (int)lround(cur.y));
        prev = cur;
    }
}

int main() {
    int np = (int)ask("Number of control points", 7);
    if (np < 2) np = 2;
    if (np > 20) np = 20;

    Pt def[7] = {{60,400}, {140,110}, {260,430}, {360,90},
                 {480,380}, {560,140}, {610,280}};

    vector<Pt> p;
    printf("Control points (x y).  Press Enter to keep a default.\n");
    for (int i = 0; i < np; i++) {
        Pt q = (i < 7) ? def[i] : Pt{60.0 + 80.0 * i, 240.0};
        char label[48];
        snprintf(label, sizeof(label), "  P%d x", i + 1);
        q.x = ask(label, q.x);
        snprintf(label, sizeof(label), "  P%d y", i + 1);
        q.y = ask(label, q.y);
        p.push_back(q);
    }

    int k = (int)ask("B-spline order k", 4);
    if (k < 2) k = 2;
    if (k > np) k = np;

    int k2 = (int)ask("Comparison order k2", 3);
    if (k2 < 2) k2 = 2;
    if (k2 > np) k2 = np;

    // Uniform knot vectors: order k needs np+k knots, order k2 needs np+k2.
    vector<double> t(np + k);
    for (int i = 0; i < (int)t.size(); i++) t[i] = i;
    vector<double> t2(np + k2);
    for (int i = 0; i < (int)t2.size(); i++) t2[i] = i;

    printf("\nControl points: %d\n", np);
    printf("Uniform knot vector for k  : ");
    for (int i = 0; i < (int)t.size(); i++) printf("%g ", t[i]);
    printf("\n");
    printf("Uniform knot vector for k2 : ");
    for (int i = 0; i < (int)t2.size(); i++) printf("%g ", t2[i]);
    printf("\n");
    printf("Order k = %d, parameter domain [%g, %g]\n",
           k, t[k - 1], t[np]);
    printf("Order k2 = %d, parameter domain [%g, %g]\n",
           k2, t2[k2 - 1], t2[np]);

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Control polygon and points.
    setcolor(DARKGRAY);
    for (int i = 0; i + 1 < (int)p.size(); i++)
        line((int)lround(p[i].x), (int)lround(p[i].y),
             (int)lround(p[i + 1].x), (int)lround(p[i + 1].y));

    setcolor(WHITE);
    for (int i = 0; i < (int)p.size(); i++)
        circle((int)lround(p[i].x), (int)lround(p[i].y), 4);

    drawCurve(k,  p, t, YELLOW);
    drawCurve(k2, p, t2, CYAN);

    setcolor(WHITE);
    outtextxy(10, 8, "B-spline by Cox-de Boor recursion (uniform knots)");
    setcolor(YELLOW);
    outtextxy(10, 26, "YELLOW: order k");
    setcolor(CYAN);
    outtextxy(10, 44, "CYAN: comparison order k2");
    setcolor(WHITE);
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
