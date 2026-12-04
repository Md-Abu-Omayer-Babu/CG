/*
 * Experiment 11 : Weiler-Atherton polygon clipping
 * --------------------------------------------------------------------
 * Short exam version: clip polygon = rectangle (the usual lab case).
 * 1. Insert every subject/rectangle intersection into the subject list,
 *    marked as ENTRY (outside -> inside) or EXIT (inside -> outside).
 * 2. Start at an ENTRY intersection.
 * 3. Walk forward along the subject polygon while inside.
 * 4. At an EXIT intersection, switch to the rectangle and walk forward
 *    (same orientation) to the next ENTRY intersection (adding corners).
 * 5. Repeat until the starting intersection is reached.
 * Subject polygon is reversed if needed so both polygons have the same
 * orientation (positive shoelace area = clockwise on screen).
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <vector>
#include <algorithm>

using namespace std;

struct Pt { double x, y; };
struct SeqPt { Pt p; int kind; int hit; };   /* 0=vertex 1=entry 2=exit */
struct Hit { Pt p; double rt; bool entry; int seq; };

int xmin = 180, ymin = 140, xmax = 480, ymax = 380;
const double EPS = 1e-7;

double polyArea(const vector<Pt>& p) {
    double s = 0;
    for (int i = 0; i < (int)p.size(); i++) {
        int j = (i + 1) % p.size();
        s += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return s / 2.0;
}

bool inside(Pt p) {
    return p.x >= xmin - EPS && p.x <= xmax + EPS &&
           p.y >= ymin - EPS && p.y <= ymax + EPS;
}

/* Position of a boundary point on the rectangle, 0..4 (corners 0,1,2,3) */
double perim(Pt p) {
    double w = xmax - xmin, h = ymax - ymin;
    if (fabs(p.y - ymin) < 1e-6) return (p.x - xmin) / w;
    if (fabs(p.x - xmax) < 1e-6) return 1.0 + (p.y - ymin) / h;
    if (fabs(p.y - ymax) < 1e-6) return 2.0 + (xmax - p.x) / w;
    return 3.0 + (ymax - p.y) / h;
}

Pt rectPoint(double t) {
    double w = xmax - xmin, h = ymax - ymin;
    int k = (int)floor(t) % 4;
    double f = t - floor(t);
    if (k == 0) return Pt{xmin + f * w, (double)ymin};
    if (k == 1) return Pt{(double)xmax, ymin + f * h};
    if (k == 2) return Pt{xmax - f * w, (double)ymax};
    return Pt{(double)xmin, ymax - f * h};
}

/* Liang-Barsky on one subject edge: is any part inside? t0..t1 */
bool clipT(double p, double q, double& t0, double& t1) {
    if (fabs(p) < 1e-9) return q >= 0;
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

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    vector<Pt> subj = {{80, 400}, {560, 400}, {320, 40}};
    if (polyArea(subj) < 0) reverse(subj.begin(), subj.end());

    /* draw input */
    setcolor(DARKGRAY);
    for (int i = 0; i < (int)subj.size(); i++) {
        int j = (i + 1) % subj.size();
        line((int)subj[i].x, (int)subj[i].y, (int)subj[j].x, (int)subj[j].y);
    }
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    /* build the subject list and the intersection list */
    vector<SeqPt> seq;
    vector<Hit> hits;
    for (int i = 0; i < (int)subj.size(); i++) {
        SeqPt v; v.p = subj[i]; v.kind = 0; v.hit = -1;
        seq.push_back(v);

        Pt a = subj[i], b = subj[(i + 1) % subj.size()];
        double t0, t1;
        if (!clipEdge(a, b, t0, t1)) continue;

        double ts[2] = {t0, t1};
        for (int k = 0; k < 2; k++) {
            double t = ts[k];
            if (t <= EPS || t >= 1 - EPS) continue;   /* not a crossing */
            Pt q = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
            SeqPt s; s.p = q; s.kind = (k == 0) ? 1 : 2;
            s.hit = (int)hits.size();
            seq.push_back(s);
            Hit h; h.p = q; h.rt = perim(q); h.entry = (k == 0);
            h.seq = (int)seq.size() - 1;
            hits.push_back(h);
        }
    }

    /* find first entry intersection */
    int start = -1;
    for (int i = 0; i < (int)hits.size(); i++)
        if (hits[i].entry) { start = i; break; }

    vector<Pt> out;
    if (start >= 0) {
        int startSeq = hits[start].seq;
        int curSeq = startSeq;
        int guard = 0;
        while (guard++ < 100) {
            out.push_back(seq[curSeq].p);
            int idx = (curSeq + 1) % seq.size();

            while (true) {
                SeqPt& s = seq[idx];
                if (s.kind == 0) {                     /* subject vertex */
                    if (inside(s.p)) out.push_back(s.p);
                    idx = (idx + 1) % seq.size();
                } else if (s.kind == 2) {              /* exit */
                    out.push_back(s.p);
                    double exT = hits[s.hit].rt;
                    int next = -1;
                    double best = 1e9;
                    for (int k = 0; k < (int)hits.size(); k++) {
                        if (!hits[k].entry) continue;
                        double d = hits[k].rt - exT;
                        while (d <= EPS) d += 4.0;
                        if (d < best) { best = d; next = k; }
                    }
                    if (next < 0) { curSeq = startSeq; break; }

                    vector<pair<double, Pt> > corners;
                    for (int c = 0; c < 4; c++) {
                        double d = c - exT;
                        while (d <= EPS) d += 4.0;
                        if (d < best) corners.push_back(make_pair(d, rectPoint(c)));
                    }
                    sort(corners.begin(), corners.end(),
                         [](const pair<double, Pt>& a, const pair<double, Pt>& b)
                         { return a.first < b.first; });
                    for (int c = 0; c < (int)corners.size(); c++)
                        out.push_back(corners[c].second);

                    curSeq = hits[next].seq;
                    break;
                } else {                               /* entry */
                    idx = (idx + 1) % seq.size();
                }
            }
            if (curSeq == startSeq) break;
        }
    } else if (inside(subj[0])) {
        out = subj;                                    /* no crossings */
    }

    /* draw result */
    setcolor(YELLOW);
    for (int i = 0; i < (int)out.size(); i++) {
        int j = (i + 1) % out.size();
        line((int)(out[i].x + 0.5), (int)(out[i].y + 0.5),
             (int)(out[j].x + 0.5), (int)(out[j].y + 0.5));
    }

    setcolor(WHITE);
    outtextxy(15, 10, "Weiler-Atherton polygon clipping");
    outtextxy(15, 30, "GRAY subject, WHITE window, YELLOW clipped");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
