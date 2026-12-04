// Exp 12 - Sutherland-Hodgman polygon clipping
#include <graphics.h>
#include <conio.h>
#include <vector>

using namespace std;

struct Pt { double x, y; };

int xmin = 150, ymin = 110, xmax = 490, ymax = 370;

// edge: 0 = left, 1 = right, 2 = top, 3 = bottom
bool inside(Pt p, int edge) {
    if (edge == 0) return p.x >= xmin;
    if (edge == 1) return p.x <= xmax;
    if (edge == 2) return p.y >= ymin;
    return p.y <= ymax;
}

Pt intersection(Pt a, Pt b, int edge) {
    double t;
    if (edge == 0)      t = (xmin - a.x) / (b.x - a.x);
    else if (edge == 1) t = (xmax - a.x) / (b.x - a.x);
    else if (edge == 2) t = (ymin - a.y) / (b.y - a.y);
    else                t = (ymax - a.y) / (b.y - a.y);

    Pt p = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
    return p;
}

vector<Pt> clipOneEdge(vector<Pt> in, int edge) {
    vector<Pt> out;
    int n = (int)in.size();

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

void drawPoly(vector<Pt> p, int color) {
    if (p.size() < 2) return;
    setcolor(color);
    for (int i = 0; i < (int)p.size(); i++) {
        int j = (i + 1) % p.size();
        line((int)(p[i].x + 0.5), (int)(p[i].y + 0.5),
             (int)(p[j].x + 0.5), (int)(p[j].y + 0.5));
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    vector<Pt> poly = {{80, 400}, {560, 400}, {320, 40}};

    drawPoly(poly, DARKGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    vector<Pt> result = poly;
    result = clipOneEdge(result, 0);   // left
    result = clipOneEdge(result, 1);   // right
    result = clipOneEdge(result, 2);   // top
    result = clipOneEdge(result, 3);   // bottom

    drawPoly(result, YELLOW);

    setcolor(WHITE);
    outtextxy(15, 10, "Sutherland-Hodgman: GRAY subject, YELLOW clipped");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
