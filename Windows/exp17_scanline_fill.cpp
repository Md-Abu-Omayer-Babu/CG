#define NOMINMAX   // keep windows.h from defining min/max macros
// Exp 17 - scan-line polygon fill using an Edge Table (ET) and an
//          Active Edge Table (AET)
//
// The ET is built once: every non-horizontal edge is placed in the bucket of
// its lower y, together with ymax, the x at that y and 1/m.  For each scan
// line the bucket is added to the AET, finished edges are removed, the AET
// is sorted by x, pairs are filled, and x is increased by 1/m.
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

struct Edge {
    int ymax;
    double x;
    double invSlope;
};

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

int main() {
    Pt def[10] = {
        {320,  50}, {390, 180}, {540, 140}, {455, 265}, {520, 410},
        {320, 330}, {120, 410}, {185, 265}, {100, 140}, {250, 180}
    };

    int n = (int)ask("Number of polygon vertices", 10);
    if (n < 3) n = 3;
    if (n > 40) n = 40;

    vector<Pt> poly;
    printf("Polygon vertices (x y).  Press Enter to keep a default.\n");
    for (int i = 0; i < n; i++) {
        Pt p = (i < 10) ? def[i] : Pt{320.0, 240.0};
        char label[48];
        snprintf(label, sizeof(label), "  vertex %d x", i + 1);
        p.x = ask(label, p.x);
        snprintf(label, sizeof(label), "  vertex %d y", i + 1);
        p.y = ask(label, p.y);
        poly.push_back(p);
    }

    int ymin = 479, ymax = 0;
    for (int i = 0; i < n; i++) {
        ymin = min(ymin, (int)floor(poly[i].y));
        ymax = max(ymax, (int)ceil(poly[i].y));
    }
    ymin = max(ymin, 0);
    ymax = min(ymax, 479);

    // Build the Edge Table: one bucket per scan line.
    vector<vector<Edge>> et(480);
    printf("\n  Edge Table (ET):\n");
    for (int i = 0; i < n; i++) {
        Pt a = poly[i];
        Pt b = poly[(i + 1) % n];
        if (fabs(a.y - b.y) < 1e-9) continue;     // horizontal: skip

        if (a.y > b.y) swap(a, b);
        double inv = (b.x - a.x) / (b.y - a.y);
        int yStart = max(0, (int)ceil(a.y));
        int yEnd   = min(479, (int)ceil(b.y));
        if (yStart >= yEnd) continue;

        Edge e;
        e.ymax = yEnd;
        e.x = a.x + (yStart - a.y) * inv;
        e.invSlope = inv;
        et[yStart].push_back(e);

        printf("    bucket y=%3d : ymax=%3d  x=%7.2f  1/m=%7.3f\n",
               yStart, e.ymax, e.x, e.invSlope);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    vector<Edge> aet;
    setcolor(YELLOW);

    printf("\n  Sample Active Edge Tables (AET):\n");
    for (int y = ymin; y <= ymax; y++) {
        // Add the edges that start on this scan line.
        for (size_t k = 0; k < et[y].size(); k++) aet.push_back(et[y][k]);

        // Remove edges that end before this scan line.
        aet.erase(remove_if(aet.begin(), aet.end(),
                            [y](const Edge& e) { return e.ymax <= y; }),
                  aet.end());

        // Sort the active edges by their current x.
        sort(aet.begin(), aet.end(),
             [](const Edge& p, const Edge& q) { return p.x < q.x; });

        if (y % 40 == 0 && !aet.empty()) {
            printf("    y=%3d : ", y);
            for (size_t k = 0; k < aet.size(); k++)
                printf("(x=%.1f,ymax=%d) ", aet[k].x, aet[k].ymax);
            printf("\n");
        }

        // Fill between pairs of intersections.
        for (size_t k = 0; k + 1 < aet.size(); k += 2) {
            int xa = (int)ceil(aet[k].x);
            int xb = (int)floor(aet[k + 1].x);
            for (int x = xa; x <= xb; x++) putpixel(x, y, YELLOW);
        }

        // Advance every active edge to the next scan line.
        for (size_t k = 0; k < aet.size(); k++) aet[k].x += aet[k].invSlope;
    }

    // Outline.
    setcolor(WHITE);
    for (int i = 0; i < n; i++)
        line((int)lround(poly[i].x), (int)lround(poly[i].y),
             (int)lround(poly[(i + 1) % n].x),
             (int)lround(poly[(i + 1) % n].y));

    setcolor(WHITE);
    outtextxy(10, 8, "Scan-line fill with ET and AET");
    outtextxy(10, 26, "ET and sample AET printed on the console");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
