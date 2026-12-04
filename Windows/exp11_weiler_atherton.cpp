// Exp 11 - Weiler-Atherton polygon clipping (rectangular window)
//
// Steps:
//   1. Put every subject/window intersection into the subject list.
//      Mark it ENTRY (outside -> inside) or EXIT (inside -> outside).
//   2. Start at an ENTRY point.
//   3. Walk along the subject polygon while inside.
//   4. At an EXIT point, walk along the rectangle (same direction) to the
//      next ENTRY point, adding the rectangle corners on the way.
//   5. Stop when you return to the starting point.
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <vector>

using namespace std;

struct Pt { double x, y; };

// kind: 0 = subject vertex, 1 = entry, 2 = exit
struct SeqPt { Pt p; int kind; int cross; };

struct Cross { double t; bool entry; int seq; };

int xmin = 180, ymin = 140, xmax = 480, ymax = 380;
const double EPS = 1e-7;

bool inside(Pt p) {
    return p.x >= xmin - EPS && p.x <= xmax + EPS &&
           p.y >= ymin - EPS && p.y <= ymax + EPS;
}

// Position of a point on the rectangle: 0..1 top, 1..2 right,
// 2..3 bottom, 3..4 left.
double boundaryT(Pt p) {
    double w = xmax - xmin, h = ymax - ymin;
    if (fabs(p.y - ymin) < 1e-6) return (p.x - xmin) / w;
    if (fabs(p.x - xmax) < 1e-6) return 1.0 + (p.y - ymin) / h;
    if (fabs(p.y - ymax) < 1e-6) return 2.0 + (xmax - p.x) / w;
    return 3.0 + (ymax - p.y) / h;
}

// The point at position t on the rectangle.
Pt boundaryPoint(double t) {
    double w = xmax - xmin, h = ymax - ymin;
    int edge = (int)floor(t) % 4;
    double f = t - floor(t);

    if (edge == 0) return Pt{xmin + f * w, (double)ymin};
    if (edge == 1) return Pt{(double)xmax, ymin + f * h};
    if (edge == 2) return Pt{xmax - f * w, (double)ymax};
    return Pt{(double)xmin, ymax - f * h};
}

// Liang-Barsky test for one subject edge.  t0..t1 is the part inside.
bool clipT(double p, double q, double &t0, double &t1) {
    if (fabs(p) < 1e-9) return q >= 0;
    double r = q / p;
    if (p < 0) { if (r > t1) return false; if (r > t0) t0 = r; }
    else       { if (r < t0) return false; if (r < t1) t1 = r; }
    return true;
}

bool clipEdge(Pt a, Pt b, double &t0, double &t1) {
    double dx = b.x - a.x, dy = b.y - a.y;
    t0 = 0; t1 = 1;
    return clipT(-dx, a.x - xmin, t0, t1) &&
           clipT( dx, xmax - a.x, t0, t1) &&
           clipT(-dy, a.y - ymin, t0, t1) &&
           clipT( dy, ymax - a.y, t0, t1);
}

void addCross(vector<SeqPt> &list, vector<Cross> &crosses, Pt p, bool entry) {
    SeqPt s;
    s.p = p;
    s.kind = entry ? 1 : 2;
    s.cross = (int)crosses.size();
    list.push_back(s);

    Cross c;
    c.t = boundaryT(p);
    c.entry = entry;
    c.seq = (int)list.size() - 1;
    crosses.push_back(c);
}

void drawList(const vector<Pt> &p, int color) {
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

    // Clockwise on screen, same direction as the rectangle below.
    Pt pts[3] = {{320, 40}, {560, 400}, {80, 400}};
    vector<Pt> subject(pts, pts + 3);

    drawList(subject, DARKGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    vector<SeqPt> list;
    vector<Cross> crosses;

    for (int i = 0; i < (int)subject.size(); i++) {
        SeqPt vertex;
        vertex.p = subject[i];
        vertex.kind = 0;
        vertex.cross = -1;
        list.push_back(vertex);

        Pt a = subject[i];
        Pt b = subject[(i + 1) % subject.size()];
        double t0, t1;
        if (!clipEdge(a, b, t0, t1)) continue;

        if (t0 > EPS && t0 < 1 - EPS)
            addCross(list, crosses, Pt{a.x + t0 * (b.x - a.x),
                                       a.y + t0 * (b.y - a.y)}, true);

        if (t1 > EPS && t1 < 1 - EPS)
            addCross(list, crosses, Pt{a.x + t1 * (b.x - a.x),
                                       a.y + t1 * (b.y - a.y)}, false);
    }

    int start = -1;
    for (int i = 0; i < (int)crosses.size(); i++)
        if (crosses[i].entry) { start = i; break; }

    vector<Pt> result;

    if (start < 0) {
        if (inside(subject[0])) result = subject;
    } else {
        int startSeq = crosses[start].seq;
        int cur = startSeq;

        for (int guard = 0; guard < 100; guard++) {
            result.push_back(list[cur].p);
            int i = (cur + 1) % list.size();

            while (true) {
                if (list[i].kind == 0) {          // subject vertex
                    if (inside(list[i].p)) result.push_back(list[i].p);
                    i = (i + 1) % list.size();
                } else if (list[i].kind == 2) {   // exit: switch to rectangle
                    result.push_back(list[i].p);

                    double exitT = crosses[list[i].cross].t;
                    int next = -1;
                    double best = 1e9;
                    for (int k = 0; k < (int)crosses.size(); k++) {
                        if (!crosses[k].entry) continue;
                        double d = crosses[k].t - exitT;
                        while (d <= EPS) d += 4.0;
                        if (d < best) { best = d; next = k; }
                    }
                    if (next < 0) { cur = startSeq; break; }

                    // Add rectangle corners between EXIT and the next ENTRY.
                    int corner = (int)floor(exitT) + 1;
                    while (corner < exitT + best) {
                        result.push_back(boundaryPoint(corner));
                        corner++;
                    }

                    cur = crosses[next].seq;
                    break;
                } else {                          // entry point
                    i = (i + 1) % list.size();
                }
            }

            if (cur == startSeq) break;
        }
    }

    drawList(result, YELLOW);

    setcolor(WHITE);
    outtextxy(15, 10, "Weiler-Atherton: GRAY subject, YELLOW clipped");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
