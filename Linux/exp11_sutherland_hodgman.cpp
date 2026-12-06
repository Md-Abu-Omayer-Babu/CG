// Exp 11 - Sutherland-Hodgman polygon clipping against a rectangular window
//
// The subject polygon is clipped against the left, right, bottom and top
// edges in turn.  The vertex list after every stage is printed on the
// console, and the final clipped polygon is drawn on screen.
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

int xmin = 150, ymin = 110, xmax = 490, ymax = 370;

enum Edge { LEFT = 0, RIGHT = 1, BOTTOM = 2, TOP = 3 };

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

const char* edgeName(int e) {
    if (e == LEFT)   return "LEFT   (x >= xmin)";
    if (e == RIGHT)  return "RIGHT  (x <= xmax)";
    if (e == BOTTOM) return "BOTTOM (y <= ymax)";
    return "TOP    (y >= ymin)";
}

bool inside(Pt p, int edge) {
    if (edge == LEFT)   return p.x >= xmin;
    if (edge == RIGHT)  return p.x <= xmax;
    if (edge == BOTTOM) return p.y <= ymax;
    return p.y >= ymin;
}

Pt intersection(Pt a, Pt b, int edge) {
    double t;
    if (edge == LEFT) {
        t = (xmin - a.x) / (b.x - a.x);
    } else if (edge == RIGHT) {
        t = (xmax - a.x) / (b.x - a.x);
    } else if (edge == BOTTOM) {
        t = (ymax - a.y) / (b.y - a.y);
    } else {
        t = (ymin - a.y) / (b.y - a.y);
    }
    Pt p = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
    return p;
}

vector<Pt> clipOneEdge(const vector<Pt>& in, int edge) {
    vector<Pt> out;
    int n = (int)in.size();
    if (n == 0) return out;

    for (int i = 0; i < n; i++) {
        Pt a = in[i];
        Pt b = in[(i + 1) % n];
        bool aIn = inside(a, edge);
        bool bIn = inside(b, edge);

        if (aIn) out.push_back(a);
        if (aIn != bIn) out.push_back(intersection(a, b, edge));
    }
    return out;
}

void printList(const char* name, const vector<Pt>& p) {
    printf("  %-18s (%d): ", name, (int)p.size());
    for (size_t i = 0; i < p.size(); i++)
        printf("(%.1f,%.1f) ", p[i].x, p[i].y);
    printf("\n");
}

void drawPoly(const vector<Pt>& p, int color) {
    if (p.size() < 2) return;
    setcolor(color);
    for (size_t i = 0; i < p.size(); i++) {
        size_t j = (i + 1) % p.size();
        line((int)lround(p[i].x), (int)lround(p[i].y),
             (int)lround(p[j].x), (int)lround(p[j].y));
    }
}

int main() {
    printf("Clip window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = (int)ask("xmin", xmin);
    ymin = (int)ask("ymin", ymin);
    xmax = (int)ask("xmax", xmax);
    ymax = (int)ask("ymax", ymax);

    int n = (int)ask("Number of polygon vertices", 5);
    if (n < 3) n = 3;
    if (n > 40) n = 40;

    Pt def[5] = {{80,400}, {560,400}, {600,180}, {320,40}, {40,180}};
    vector<Pt> poly;
    for (int i = 0; i < n; i++) {
        Pt p = (i < 5) ? def[i] : Pt{320.0, 240.0};
        char label[48];
        snprintf(label, sizeof(label), "  vertex %d x", i + 1);
        p.x = ask(label, p.x);
        snprintf(label, sizeof(label), "  vertex %d y", i + 1);
        p.y = ask(label, p.y);
        poly.push_back(p);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    drawPoly(poly, LIGHTGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    printf("\n  Sutherland-Hodgman vertex lists\n");
    printf("  ------------------------------------------------------------\n");
    printList("Initial", poly);

    vector<Pt> result = poly;
    const int order[4] = {LEFT, RIGHT, BOTTOM, TOP};
    for (int k = 0; k < 4; k++) {
        result = clipOneEdge(result, order[k]);
        char name[48];
        snprintf(name, sizeof(name), "After %s", edgeName(order[k]));
        printList(name, result);
    }

    if (result.empty())
        printf("\n  The polygon is completely outside the window.\n");

    drawPoly(result, YELLOW);

    setcolor(WHITE);
    outtextxy(10, 8, "Sutherland-Hodgman: GRAY subject, YELLOW clipped");
    outtextxy(10, 26, "Vertex list after each stage printed on the console");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
