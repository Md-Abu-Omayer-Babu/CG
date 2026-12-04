/*
 * Experiment 12 : Sutherland-Hodgman polygon clipping
 * The polygon is clipped against one window edge at a time.
 * For every edge (a -> b) of the input polygon:
 *   inside(a)                 -> output a
 *   inside(a) != inside(b)    -> output intersection(a,b)
 * Repeat for LEFT, RIGHT, TOP, BOTTOM.
 */
#include <graphics.h>
#include <conio.h>
#include <vector>

using namespace std;

struct Pt { double x, y; };

int xmin = 150, ymin = 110, xmax = 490, ymax = 370;

bool inside(Pt p, int edge) {
    if (edge == 0) return p.x >= xmin;   /* left   */
    if (edge == 1) return p.x <= xmax;   /* right  */
    if (edge == 2) return p.y >= ymin;   /* top    */
    return p.y <= ymax;                  /* bottom */
}

Pt intersect(Pt a, Pt b, int edge) {
    double t;
    if (edge == 0)      t = (xmin - a.x) / (b.x - a.x);
    else if (edge == 1) t = (xmax - a.x) / (b.x - a.x);
    else if (edge == 2) t = (ymin - a.y) / (b.y - a.y);
    else                t = (ymax - a.y) / (b.y - a.y);
    Pt p = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
    return p;
}

vector<Pt> clipAgainst(const vector<Pt>& in, int edge) {
    vector<Pt> out;
    int n = (int)in.size();
    for (int i = 0; i < n; i++) {
        Pt a = in[i], b = in[(i + 1) % n];
        bool ai = inside(a, edge), bi = inside(b, edge);
        if (ai) out.push_back(a);
        if (ai != bi) out.push_back(intersect(a, b, edge));
    }
    return out;
}

void drawPoly(const vector<Pt>& p, int c) {
    setcolor(c);
    for (int i = 0; i < (int)p.size(); i++) {
        int j = (i + 1) % p.size();
        line((int)(p[i].x + 0.5), (int)(p[i].y + 0.5),
             (int)(p[j].x + 0.5), (int)(p[j].y + 0.5));
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    vector<Pt> poly;
    poly.push_back(Pt{ 80, 400});
    poly.push_back(Pt{560, 400});
    poly.push_back(Pt{320,  40});

    drawPoly(poly, DARKGRAY);

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    vector<Pt> out = poly;
    out = clipAgainst(out, 0);      /* left   */
    out = clipAgainst(out, 1);      /* right  */
    out = clipAgainst(out, 2);      /* top    */
    out = clipAgainst(out, 3);      /* bottom */

    drawPoly(out, YELLOW);

    setcolor(WHITE);
    outtextxy(15, 10, "Sutherland-Hodgman polygon clipping");
    outtextxy(15, 30, "GRAY subject, WHITE window, YELLOW clipped");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
