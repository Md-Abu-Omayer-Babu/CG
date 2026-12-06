// Exp 12 - Weiler-Atherton polygon clipping against a rectangular window
//
// The subject polygon is concave and intersects the window in two separate
// places, so the result consists of more than one polygon.  Every crossing
// is marked ENTRY (outside -> inside) or EXIT (inside -> outside); the
// traversal follows the subject boundary, and at an EXIT it follows the
// window boundary to the next ENTRY.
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

// kind: 0 = subject vertex, 1 = entry, 2 = exit
struct SeqPt { Pt p; int kind; int cross; };
struct Cross { double t; bool entry; int seq; };

int xmin = 180, ymin = 140, xmax = 480, ymax = 380;
const double EPS = 1e-7;

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

bool inside(Pt p) {
    return p.x >= xmin - EPS && p.x <= xmax + EPS &&
           p.y >= ymin - EPS && p.y <= ymax + EPS;
}

double shoelace(const vector<Pt>& p) {
    double a = 0;
    int n = (int)p.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        a += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return a * 0.5;
}

bool pointInPoly(Pt q, const vector<Pt>& p) {
    bool in = false;
    int n = (int)p.size();
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (((p[i].y > q.y) != (p[j].y > q.y)) &&
            (q.x < (p[j].x - p[i].x) * (q.y - p[i].y) /
                       (p[j].y - p[i].y) + p[i].x))
            in = !in;
    }
    return in;
}

// Parameter 0..4 along the window, clockwise from the top-left corner.
double boundaryT(Pt p) {
    double w = xmax - xmin, h = ymax - ymin;
    if (fabs(p.y - ymin) < 1e-6) return (p.x - xmin) / w;
    if (fabs(p.x - xmax) < 1e-6) return 1.0 + (p.y - ymin) / h;
    if (fabs(p.y - ymax) < 1e-6) return 2.0 + (xmax - p.x) / w;
    return 3.0 + (ymax - p.y) / h;
}

Pt boundaryPoint(double t) {
    double w = xmax - xmin, h = ymax - ymin;
    double u = fmod(t, 4.0);
    if (u < 0) u += 4.0;
    int edge = (int)floor(u);
    double f = u - edge;

    if (edge == 0) return Pt{xmin + f * w, (double)ymin};
    if (edge == 1) return Pt{(double)xmax, ymin + f * h};
    if (edge == 2) return Pt{xmax - f * w, (double)ymax};
    return Pt{(double)xmin, ymax - f * h};
}

// Liang-Barsky test for one subject edge: [t0,t1] is the part inside.
bool clipT(double p, double q, double& t0, double& t1) {
    if (fabs(p) < 1e-12) return q >= 0;
    double r = q / p;
    if (p < 0) { if (r > t1) return false; if (r > t0) t0 = r; }
    else       { if (r < t0) return false; if (r < t1) t1 = r; }
    return true;
}

bool clipEdge(Pt a, Pt b, double& t0, double& t1) {
    double dx = b.x - a.x, dy = b.y - a.y;
    t0 = 0; t1 = 1;
    return clipT(-dx, a.x - xmin, t0, t1) &&
           clipT( dx, xmax - a.x, t0, t1) &&
           clipT(-dy, a.y - ymin, t0, t1) &&
           clipT( dy, ymax - a.y, t0, t1);
}

vector<SeqPt> list;
vector<Cross> crosses;

void addCross(Pt p, bool entry) {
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

int nextEntryClockwise(double exitT) {
    int best = -1;
    double bestD = 1e9;
    for (int k = 0; k < (int)crosses.size(); k++) {
        if (!crosses[k].entry) continue;
        double d = crosses[k].t - exitT;
        while (d <= EPS) d += 4.0;
        if (d < bestD) { bestD = d; best = k; }
    }
    return best;
}

// Add the window corners strictly between the EXIT and the ENTRY.
void addCorners(vector<Pt>& out, double exitT, double entryT) {
    double d = entryT - exitT;
    while (d <= EPS) d += 4.0;

    int corner = (int)floor(exitT + EPS) + 1;
    while (corner < exitT + d - EPS) {
        out.push_back(boundaryPoint(corner));
        corner++;
    }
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

void printPoly(const char* name, const vector<Pt>& p) {
    printf("  %s (%d): ", name, (int)p.size());
    for (size_t i = 0; i < p.size(); i++)
        printf("(%.1f,%.1f) ", p[i].x, p[i].y);
    printf("\n");
}

int main() {
    printf("Clip window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = (int)ask("xmin", xmin);
    ymin = (int)ask("ymin", ymin);
    xmax = (int)ask("xmax", xmax);
    ymax = (int)ask("ymax", ymax);

    // A thick inverted-U (arch).  Its two legs cross the window separately,
    // so the clipped result is two polygons.
    Pt def[8] = {{100,40}, {540,40}, {540,440}, {420,440},
                 {420,100}, {220,100}, {220,440}, {100,440}};

    int n = (int)ask("Number of subject vertices", 8);
    if (n < 3) n = 3;
    if (n > 40) n = 40;

    vector<Pt> subject;
    for (int i = 0; i < n; i++) {
        Pt p = (i < 8) ? def[i] : Pt{320.0, 240.0};
        char label[48];
        snprintf(label, sizeof(label), "  vertex %d x", i + 1);
        p.x = ask(label, p.x);
        snprintf(label, sizeof(label), "  vertex %d y", i + 1);
        p.y = ask(label, p.y);
        subject.push_back(p);
    }

    // Make the subject clockwise (same direction as the window).
    if (shoelace(subject) < 0) reverse(subject.begin(), subject.end());

    // Insert every crossing into the subject list.
    for (int i = 0; i < (int)subject.size(); i++) {
        SeqPt vertex;
        vertex.p = subject[i];
        vertex.kind = 0;
        vertex.cross = -1;
        list.push_back(vertex);

        Pt a = subject[i];
        Pt b = subject[(i + 1) % subject.size()];
        bool aIn = inside(a), bIn = inside(b);
        double t0, t1;

        if (!clipEdge(a, b, t0, t1)) continue;
        if (aIn && bIn) continue;

        if (!aIn && bIn) {
            if (t0 > EPS && t0 < 1 - EPS)
                addCross(Pt{a.x + t0 * (b.x - a.x),
                            a.y + t0 * (b.y - a.y)}, true);
        } else if (aIn && !bIn) {
            if (t1 > EPS && t1 < 1 - EPS)
                addCross(Pt{a.x + t1 * (b.x - a.x),
                            a.y + t1 * (b.y - a.y)}, false);
        } else {
            if (t1 - t0 > EPS) {
                if (t0 > EPS && t0 < 1 - EPS)
                    addCross(Pt{a.x + t0 * (b.x - a.x),
                                a.y + t0 * (b.y - a.y)}, true);
                if (t1 > EPS && t1 < 1 - EPS)
                    addCross(Pt{a.x + t1 * (b.x - a.x),
                                a.y + t1 * (b.y - a.y)}, false);
            }
        }
    }

    printf("\n  Intersections (in subject order):\n");
    for (int k = 0; k < (int)crosses.size(); k++)
        printf("    #%d %-5s (%.1f, %.1f)  boundary t = %.3f\n",
               k + 1, crosses[k].entry ? "ENTRY" : "EXIT",
               list[crosses[k].seq].p.x, list[crosses[k].seq].p.y,
               crosses[k].t);

    vector<vector<Pt>> outputs;
    vector<char> used(crosses.size(), 0);

    if (crosses.empty()) {
        bool anyIn = false;
        for (size_t i = 0; i < subject.size(); i++)
            if (inside(subject[i])) anyIn = true;

        if (anyIn) {
            outputs.push_back(subject);
        } else if (pointInPoly(Pt{(xmin + xmax) / 2.0,
                                  (ymin + ymax) / 2.0}, subject)) {
            outputs.push_back({Pt{(double)xmin, (double)ymin},
                               Pt{(double)xmax, (double)ymin},
                               Pt{(double)xmax, (double)ymax},
                               Pt{(double)xmin, (double)ymax}});
        }
    } else {
        // Start at every unvisited ENTRY, follow the subject, and at an EXIT
        // follow the window boundary to the next ENTRY.
        for (int s = 0; s < (int)crosses.size(); s++) {
            if (!crosses[s].entry || used[s]) continue;

            vector<Pt> poly;
            int startSeq = crosses[s].seq;
            int cur = startSeq;
            poly.push_back(list[cur].p);

            bool closed = false;
            int guard = 0;

            while (!closed && guard++ < 500) {
                int i = (cur + 1) % (int)list.size();
                bool switched = false;
                int inner = 0;

                while (inner++ < 500) {
                    if (i == startSeq) { closed = true; break; }

                    if (list[i].kind == 0) {          // subject vertex
                        if (inside(list[i].p)) poly.push_back(list[i].p);
                        i = (i + 1) % (int)list.size();
                    } else if (list[i].kind == 2) {   // EXIT
                        poly.push_back(list[i].p);

                        double exitT = crosses[list[i].cross].t;
                        int next = nextEntryClockwise(exitT);
                        if (next < 0) { closed = true; break; }

                        double entryT = crosses[next].t;
                        if (entryT <= exitT + EPS) entryT += 4.0;
                        addCorners(poly, exitT, entryT);

                        if (next == s) {
                            closed = true;
                        } else {
                            poly.push_back(list[crosses[next].seq].p);
                            used[next] = 1;
                            cur = crosses[next].seq;
                        }
                        switched = true;
                        break;
                    } else {                          // ENTRY: skip
                        i = (i + 1) % (int)list.size();
                    }
                }

                if (closed) break;
                if (!switched) break;
            }

            used[s] = 1;

            // Remove repeated consecutive points.
            vector<Pt> clean;
            for (size_t k = 0; k < poly.size(); k++) {
                if (clean.empty() ||
                    fabs(poly[k].x - clean.back().x) > EPS ||
                    fabs(poly[k].y - clean.back().y) > EPS)
                    clean.push_back(poly[k]);
            }
            if (clean.size() > 1 &&
                fabs(clean.front().x - clean.back().x) < EPS &&
                fabs(clean.front().y - clean.back().y) < EPS)
                clean.pop_back();

            if (clean.size() >= 3) outputs.push_back(clean);
        }
    }

    printf("\n  Result: %d clipped polygon(s)\n", (int)outputs.size());
    for (size_t k = 0; k < outputs.size(); k++) {
        char name[32];
        snprintf(name, sizeof(name), "polygon %d", (int)k + 1);
        printPoly(name, outputs[k]);
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    drawPoly(subject, LIGHTGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    int colors[6] = {YELLOW, CYAN, MAGENTA, GREEN, LIGHTRED, LIGHTBLUE};
    for (size_t k = 0; k < outputs.size(); k++)
        drawPoly(outputs[k], colors[k % 6]);

    // Mark entering (green) and leaving (red) intersections.
    for (int k = 0; k < (int)crosses.size(); k++) {
        Pt p = list[crosses[k].seq].p;
        setcolor(crosses[k].entry ? GREEN : RED);
        circle((int)lround(p.x), (int)lround(p.y), 4);
    }

    setcolor(WHITE);
    outtextxy(10, 8, "Weiler-Atherton: GRAY subject, colored clipped parts");
    outtextxy(10, 26, "GREEN circle = ENTRY, RED circle = EXIT");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
