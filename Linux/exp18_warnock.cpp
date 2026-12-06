#define NOMINMAX   // keep windows.h from defining min/max macros
// Exp 18 - Warnock's area-subdivision algorithm for hidden-surface removal
//
// The screen window is classified against every polygon:
//   DISJOINT      no overlap
//   CONTAINED     all polygon vertices are inside the window
//   SURROUNDING   the window is completely inside the polygon
//   INTERSECTING  the polygon boundary crosses the window
//
// A window that is surrounded by the nearest polygon is filled immediately;
// otherwise it is divided into four quadrants and the test is repeated.  At
// the smallest windows each pixel is tested against the polygons and the
// nearest surface wins.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct Pt { double x, y; };
struct Poly { vector<Pt> v; double depth; int color; };

enum { DISJOINT = 0, CONTAINED = 1, SURROUNDING = 2, INTERSECTING = 3 };

const double EPS = 1e-9;

struct Stats {
    long long disjoint = 0, contained = 0, surrounding = 0, intersecting = 0;
    long long leaves = 0, filled = 0;
};

Stats g_stats;

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

bool inRect(Pt p, int l, int t, int r, int b) {
    return p.x >= l - EPS && p.x <= r + EPS &&
           p.y >= t - EPS && p.y <= b + EPS;
}

bool pointInPoly(Pt q, const Poly& p) {
    bool in = false;
    int n = (int)p.v.size();
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (((p.v[i].y > q.y) != (p.v[j].y > q.y)) &&
            (q.x < (p.v[j].x - p.v[i].x) * (q.y - p.v[i].y) /
                       (p.v[j].y - p.v[i].y) + p.v[i].x))
            in = !in;
    }
    return in;
}

double cross3(Pt a, Pt b, Pt c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool onSeg(Pt a, Pt b, Pt c) {
    return min(a.x, b.x) - EPS <= c.x && c.x <= max(a.x, b.x) + EPS &&
           min(a.y, b.y) - EPS <= c.y && c.y <= max(a.y, b.y) + EPS;
}

bool segIntersect(Pt a, Pt b, Pt c, Pt d) {
    double c1 = cross3(a, b, c), c2 = cross3(a, b, d);
    double c3 = cross3(c, d, a), c4 = cross3(c, d, b);

    if (((c1 > EPS && c2 < -EPS) || (c1 < -EPS && c2 > EPS)) &&
        ((c3 > EPS && c4 < -EPS) || (c3 < -EPS && c4 > EPS)))
        return true;

    if (fabs(c1) <= EPS && onSeg(a, b, c)) return true;
    if (fabs(c2) <= EPS && onSeg(a, b, d)) return true;
    if (fabs(c3) <= EPS && onSeg(c, d, a)) return true;
    if (fabs(c4) <= EPS && onSeg(c, d, b)) return true;
    return false;
}

int classify(const Poly& p, int l, int t, int r, int b) {
    bool allIn = true, anyIn = false;
    for (size_t i = 0; i < p.v.size(); i++) {
        if (inRect(p.v[i], l, t, r, b)) anyIn = true;
        else allIn = false;
    }
    if (allIn && !p.v.empty()) { g_stats.contained++; return CONTAINED; }

    Pt corner[4] = {{(double)l, (double)t}, {(double)r, (double)t},
                    {(double)r, (double)b}, {(double)l, (double)b}};
    bool allCorners = true;
    for (int i = 0; i < 4; i++)
        if (!pointInPoly(corner[i], p)) allCorners = false;
    if (allCorners) { g_stats.surrounding++; return SURROUNDING; }

    bool hit = false;
    int n = (int)p.v.size();
    Pt edge[4][2] = {{{(double)l, (double)t}, {(double)r, (double)t}},
                     {{(double)r, (double)t}, {(double)r, (double)b}},
                     {{(double)r, (double)b}, {(double)l, (double)b}},
                     {{(double)l, (double)b}, {(double)l, (double)t}}};

    for (int i = 0; i < n && !hit; i++) {
        Pt a = p.v[i], bb = p.v[(i + 1) % n];
        for (int k = 0; k < 4; k++)
            if (segIntersect(a, bb, edge[k][0], edge[k][1])) { hit = true; break; }
    }

    if (anyIn || hit) { g_stats.intersecting++; return INTERSECTING; }
    g_stats.disjoint++;
    return DISJOINT;
}

void fillRect(int l, int t, int r, int b, int color) {
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r > 639) r = 639;
    if (b > 479) b = 479;
    for (int y = t; y <= b; y++)
        for (int x = l; x <= r; x++) putpixel(x, y, color);
}

void warnock(int l, int t, int r, int b, const vector<Poly*>& polys) {
    if (l > r || t > b) return;

    struct Act { Poly* p; int c; };
    vector<Act> act;
    for (size_t i = 0; i < polys.size(); i++) {
        int c = classify(*polys[i], l, t, r, b);
        if (c != DISJOINT) act.push_back({polys[i], c});
    }
    if (act.empty()) return;

    Poly* surr = nullptr;
    double maxDepth = -1e30;
    vector<Poly*> active;
    for (size_t i = 0; i < act.size(); i++) {
        active.push_back(act[i].p);
        if (act[i].c == SURROUNDING &&
            (!surr || act[i].p->depth > surr->depth))
            surr = act[i].p;
        if (act[i].p->depth > maxDepth) maxDepth = act[i].p->depth;
    }

    // The nearest polygon covers the whole window: fill it at once.
    if (surr && surr->depth >= maxDepth - EPS) {
        fillRect(l, t, r, b, surr->color);
        g_stats.filled++;
        return;
    }

    // Small window: test each pixel centre and keep the nearest polygon.
    if (r - l <= 1 || b - t <= 1) {
        for (int y = t; y <= b; y++) {
            for (int x = l; x <= r; x++) {
                Pt q = {x + 0.5, y + 0.5};
                Poly* best = nullptr;
                for (size_t i = 0; i < active.size(); i++)
                    if (pointInPoly(q, *active[i]) &&
                        (!best || active[i]->depth > best->depth))
                        best = active[i];
                if (best) putpixel(x, y, best->color);
            }
        }
        g_stats.leaves++;
        return;
    }

    // Divide into four quadrants.
    int mx = (l + r) / 2;
    int my = (t + b) / 2;
    warnock(l,      t,      mx, my, active);
    warnock(mx + 1, t,      r,  my, active);
    warnock(l,      my + 1, mx, b,  active);
    warnock(mx + 1, my + 1, r,  b,  active);
}

const char* className(int c) {
    if (c == DISJOINT)     return "DISJOINT";
    if (c == CONTAINED)    return "CONTAINED";
    if (c == SURROUNDING)  return "SURROUNDING";
    return "INTERSECTING";
}

int main() {
    const int MAXP = 6, MAXV = 12;
    int defN[3] = {4, 3, 5};
    Pt defPts[3][MAXV] = {
        {{120,120}, {400,120}, {400,360}, {120,360}},
        {{200, 60}, {540,260}, {220,420}},
        {{320,140}, {470,240}, {400,400}, {240,400}, {170,240}}
    };
    double defDepth[3] = {10, 20, 30};
    int defColor[3] = {RED, CYAN, YELLOW};

    int np = (int)ask("Number of polygons", 3);
    if (np < 2) np = 2;
    if (np > MAXP) np = MAXP;

    vector<Poly> polys;
    int colors[16] = {BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHTGRAY,
                      DARKGRAY, LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED,
                      LIGHTMAGENTA, YELLOW, WHITE};

    for (int i = 0; i < np; i++) {
        Poly p;
        printf("Polygon %d\n", i + 1);

        int nv = (int)ask("  number of vertices", (i < 3) ? defN[i] : 4);
        if (nv < 3) nv = 3;
        if (nv > MAXV) nv = MAXV;

        for (int j = 0; j < nv; j++) {
            Pt d = (i < 3 && j < defN[i]) ? defPts[i][j]
                                          : Pt{100.0 + 40.0 * j, 100.0 + 30.0 * j};
            char label[48];
            snprintf(label, sizeof(label), "  vertex %d x", j + 1);
            d.x = ask(label, d.x);
            snprintf(label, sizeof(label), "  vertex %d y", j + 1);
            d.y = ask(label, d.y);
            p.v.push_back(d);
        }

        p.depth = ask("  depth (larger is nearer)", (i < 3) ? defDepth[i] : 10.0);
        int col = (int)ask("  colour index 0-15", (i < 3) ? defColor[i] : YELLOW);
        if (col < 0 || col > 15) col = (i < 3) ? defColor[i] : YELLOW;
        p.color = colors[col];
        polys.push_back(p);
    }

    printf("\n  Root-window classification (whole 640x480 screen):\n");
    for (int i = 0; i < (int)polys.size(); i++) {
        int c = classify(polys[i], 0, 0, 639, 479);
        printf("    polygon %d: depth = %g, colour = %d -> %s\n",
               i + 1, polys[i].depth, polys[i].color, className(c));
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    setbkcolor(BLACK);
    cleardevice();

    vector<Poly*> all;
    for (int i = 0; i < (int)polys.size(); i++) all.push_back(&polys[i]);

    warnock(0, 0, 639, 479, all);

    printf("\n  Warnock statistics:\n");
    printf("    classification calls: disjoint=%lld contained=%lld "
           "surrounding=%lld intersecting=%lld\n",
           g_stats.disjoint, g_stats.contained,
           g_stats.surrounding, g_stats.intersecting);
    printf("    windows filled directly: %lld\n", g_stats.filled);
    printf("    pixel-level leaves: %lld\n", g_stats.leaves);

    setcolor(WHITE);
    outtextxy(10, 8, "Warnock area subdivision (hidden surfaces)");
    outtextxy(10, 26, "Nearest polygon wins; see console for classification");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
