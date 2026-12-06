/* Exp 12 - Weiler-Atherton polygon clipping against a rectangular window.
 *          The concave subject (a thick arch) crosses the window twice, so
 *          the result is two separate polygons.  ENTRY/EXIT points are
 *          printed and each output polygon is drawn in a different colour.
 *
 * Turbo C++ 3.00 version.  Uses fixed-size arrays, no STL.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXSUB   20
#define MAXLIST  80
#define MAXCROSS 40
#define MAXOUT    8
#define MAXOUTP  40

#define EPS 1e-7

struct Pt { double x, y; };

/* kind: 0 = subject vertex, 1 = entry, 2 = exit */
struct SeqPt { Pt p; int kind; int cross; };
struct Cross { double t; int entry; int seq; };

int xmin = 180, ymin = 140, xmax = 480, ymax = 380;

SeqPt list[MAXLIST];
int listCount = 0;
Cross crosses[MAXCROSS];
int crossCount = 0;

Pt outputs[MAXOUT][MAXOUTP];
int outN[MAXOUT];
int outCount = 0;

static int roundI(double v) {
    return (int)floor(v + 0.5);
}

static double ask(const char *label, double def) {
    char buf[80];
    printf("%s [%g]: ", label, def);
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return def;
    if (buf[0] == '\0' || buf[0] == '\n') return def;
    return atof(buf);
}

static int askInt(const char *label, int def) {
    return (int)ask(label, (double)def);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

int inside(Pt p) {
    return (p.x >= xmin - EPS && p.x <= xmax + EPS &&
            p.y >= ymin - EPS && p.y <= ymax + EPS);
}

double shoelace(Pt p[], int n) {
    double a = 0;
    int i, j;
    for (i = 0; i < n; i++) {
        j = (i + 1) % n;
        a += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return a * 0.5;
}

int pointInPoly(Pt q, Pt p[], int n) {
    int in = 0, i, j;
    for (i = 0, j = n - 1; i < n; j = i++) {
        if (((p[i].y > q.y) != (p[j].y > q.y)) &&
            (q.x < (p[j].x - p[i].x) * (q.y - p[i].y) /
                       (p[j].y - p[i].y) + p[i].x))
            in = !in;
    }
    return in;
}

/* Parameter 0..4 along the window, clockwise from the top-left corner. */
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
    int edge;
    double f;
    Pt p;

    if (u < 0) u += 4.0;
    edge = (int)floor(u);
    f = u - edge;

    if (edge == 0)      { p.x = xmin + f * w; p.y = ymin; }
    else if (edge == 1) { p.x = xmax;         p.y = ymin + f * h; }
    else if (edge == 2) { p.x = xmax - f * w; p.y = ymax; }
    else                { p.x = xmin;         p.y = ymax - f * h; }
    return p;
}

int clipT(double p, double q, double *t0, double *t1) {
    double r;
    if (fabs(p) < 1e-12) return (q >= 0);
    r = q / p;
    if (p < 0) {
        if (r > *t1) return 0;
        if (r > *t0) *t0 = r;
    } else {
        if (r < *t0) return 0;
        if (r < *t1) *t1 = r;
    }
    return 1;
}

int clipEdge(Pt a, Pt b, double *t0, double *t1) {
    double dx = b.x - a.x, dy = b.y - a.y;
    *t0 = 0; *t1 = 1;
    return clipT(-dx, a.x - xmin, t0, t1) &&
           clipT( dx, xmax - a.x, t0, t1) &&
           clipT(-dy, a.y - ymin, t0, t1) &&
           clipT( dy, ymax - a.y, t0, t1);
}

void addCross(Pt p, int entry) {
    SeqPt s;
    Cross c;

    s.p = p;
    s.kind = entry ? 1 : 2;
    s.cross = crossCount;
    list[listCount] = s;

    c.t = boundaryT(p);
    c.entry = entry;
    c.seq = listCount;
    crosses[crossCount] = c;

    listCount++;
    crossCount++;
}

int nextEntryClockwise(double exitT) {
    int best = -1, k;
    double bestD = 1e9, d;
    for (k = 0; k < crossCount; k++) {
        if (!crosses[k].entry) continue;
        d = crosses[k].t - exitT;
        while (d <= EPS) d += 4.0;
        if (d < bestD) { bestD = d; best = k; }
    }
    return best;
}

void addCorners(Pt out[], int *outN, double exitT, double entryT) {
    double d = entryT - exitT;
    int corner;

    while (d <= EPS) d += 4.0;

    corner = (int)floor(exitT + EPS) + 1;
    while (corner < exitT + d - EPS) {
        if (*outN < MAXOUTP)
            out[(*outN)++] = boundaryPoint(corner);
        corner++;
    }
}

void drawPoly(Pt p[], int n, int color) {
    int i, j;
    if (n < 2) return;
    setcolor(color);
    for (i = 0; i < n; i++) {
        j = (i + 1) % n;
        line(roundI(p[i].x), roundI(p[i].y),
             roundI(p[j].x), roundI(p[j].y));
    }
}

void printPoly(const char *name, Pt p[], int n) {
    int i;
    printf("  %s (%d): ", name, n);
    for (i = 0; i < n; i++)
        printf("(%.1f,%.1f) ", p[i].x, p[i].y);
    printf("\n");
}

int main() {
    Pt def[8], subject[MAXSUB];
    Pt poly[MAXOUTP], clean[MAXOUTP];
    int subN, i, k, s, startSeq, cur, next, closed, switched;
    int guard, inner, polyN, cleanN, anyIn, gd, gm;
    int used[MAXCROSS];
    double t0, t1, exitT, entryT;
    int colors[6];
    char name[32];

    printf("Clip window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = askInt("xmin", xmin);
    ymin = askInt("ymin", ymin);
    xmax = askInt("xmax", xmax);
    ymax = askInt("ymax", ymax);

    def[0].x = 100; def[0].y = 40;
    def[1].x = 540; def[1].y = 40;
    def[2].x = 540; def[2].y = 440;
    def[3].x = 420; def[3].y = 440;
    def[4].x = 420; def[4].y = 100;
    def[5].x = 220; def[5].y = 100;
    def[6].x = 220; def[6].y = 440;
    def[7].x = 100; def[7].y = 440;

    subN = askInt("Number of subject vertices", 8);
    if (subN < 3) subN = 3;
    if (subN > MAXSUB) subN = MAXSUB;

    for (i = 0; i < subN; i++) {
        subject[i] = (i < 8) ? def[i] : def[0];
        sprintf(name, "  vertex %d x", i + 1);
        subject[i].x = ask(name, subject[i].x);
        sprintf(name, "  vertex %d y", i + 1);
        subject[i].y = ask(name, subject[i].y);
    }

    /* Make the subject clockwise, the same direction as the window. */
    if (shoelace(subject, subN) < 0) {
        for (i = 0; i < subN / 2; i++) {
            Pt tmp = subject[i];
            subject[i] = subject[subN - 1 - i];
            subject[subN - 1 - i] = tmp;
        }
    }

    /* Insert every crossing into the subject list. */
    listCount = 0;
    crossCount = 0;
    for (i = 0; i < subN; i++) {
        SeqPt vertex;
        Pt a, b;
        int aIn, bIn, hasInside;

        vertex.p = subject[i];
        vertex.kind = 0;
        vertex.cross = -1;
        list[listCount++] = vertex;

        a = subject[i];
        b = subject[(i + 1) % subN];
        aIn = inside(a);
        bIn = inside(b);
        hasInside = clipEdge(a, b, &t0, &t1);

        if (!hasInside) continue;
        if (aIn && bIn) continue;

        if (!aIn && bIn) {
            if (t0 > EPS && t0 < 1 - EPS) {
                Pt p;
                p.x = a.x + t0 * (b.x - a.x);
                p.y = a.y + t0 * (b.y - a.y);
                addCross(p, 1);
            }
        } else if (aIn && !bIn) {
            if (t1 > EPS && t1 < 1 - EPS) {
                Pt p;
                p.x = a.x + t1 * (b.x - a.x);
                p.y = a.y + t1 * (b.y - a.y);
                addCross(p, 0);
            }
        } else {
            if (t1 - t0 > EPS) {
                if (t0 > EPS && t0 < 1 - EPS) {
                    Pt p;
                    p.x = a.x + t0 * (b.x - a.x);
                    p.y = a.y + t0 * (b.y - a.y);
                    addCross(p, 1);
                }
                if (t1 > EPS && t1 < 1 - EPS) {
                    Pt p;
                    p.x = a.x + t1 * (b.x - a.x);
                    p.y = a.y + t1 * (b.y - a.y);
                    addCross(p, 0);
                }
            }
        }
    }

    printf("\n  Intersections (in subject order):\n");
    for (k = 0; k < crossCount; k++)
        printf("    #%d %-5s (%.1f, %.1f)  boundary t = %.3f\n",
               k + 1, crosses[k].entry ? "ENTRY" : "EXIT",
               list[crosses[k].seq].p.x, list[crosses[k].seq].p.y,
               crosses[k].t);

    outCount = 0;

    if (crossCount == 0) {
        anyIn = 0;
        for (i = 0; i < subN; i++)
            if (inside(subject[i])) anyIn = 1;

        if (anyIn) {
            for (i = 0; i < subN; i++) outputs[0][i] = subject[i];
            outN[0] = subN;
            outCount = 1;
        } else {
            Pt center;
            center.x = (xmin + xmax) / 2.0;
            center.y = (ymin + ymax) / 2.0;
            if (pointInPoly(center, subject, subN)) {
                outputs[0][0].x = xmin; outputs[0][0].y = ymin;
                outputs[0][1].x = xmax; outputs[0][1].y = ymin;
                outputs[0][2].x = xmax; outputs[0][2].y = ymax;
                outputs[0][3].x = xmin; outputs[0][3].y = ymax;
                outN[0] = 4;
                outCount = 1;
            }
        }
    } else {
        for (s = 0; s < crossCount; s++) used[s] = 0;

        for (s = 0; s < crossCount; s++) {
            if (!crosses[s].entry || used[s]) continue;

            polyN = 0;
            startSeq = crosses[s].seq;
            cur = startSeq;
            poly[polyN++] = list[cur].p;

            closed = 0;
            guard = 0;

            while (!closed && guard++ < 500) {
                i = (cur + 1) % listCount;
                switched = 0;
                inner = 0;

                while (inner++ < 500) {
                    if (i == startSeq) { closed = 1; break; }

                    if (list[i].kind == 0) {
                        if (inside(list[i].p) && polyN < MAXOUTP)
                            poly[polyN++] = list[i].p;
                        i = (i + 1) % listCount;
                    } else if (list[i].kind == 2) {
                        if (polyN < MAXOUTP) poly[polyN++] = list[i].p;

                        exitT = crosses[list[i].cross].t;
                        next = nextEntryClockwise(exitT);
                        if (next < 0) { closed = 1; break; }

                        entryT = crosses[next].t;
                        if (entryT <= exitT + EPS) entryT += 4.0;
                        addCorners(poly, &polyN, exitT, entryT);

                        if (next == s) {
                            closed = 1;
                        } else {
                            if (polyN < MAXOUTP)
                                poly[polyN++] = list[crosses[next].seq].p;
                            used[next] = 1;
                            cur = crosses[next].seq;
                        }
                        switched = 1;
                        break;
                    } else {
                        i = (i + 1) % listCount;
                    }
                }

                if (closed) break;
                if (!switched) break;
            }

            used[s] = 1;

            cleanN = 0;
            for (k = 0; k < polyN; k++) {
                if (cleanN == 0 ||
                    fabs(poly[k].x - clean[cleanN - 1].x) > EPS ||
                    fabs(poly[k].y - clean[cleanN - 1].y) > EPS)
                    clean[cleanN++] = poly[k];
            }
            if (cleanN > 1 &&
                fabs(clean[0].x - clean[cleanN - 1].x) < EPS &&
                fabs(clean[0].y - clean[cleanN - 1].y) < EPS)
                cleanN--;

            if (cleanN >= 3 && outCount < MAXOUT) {
                for (i = 0; i < cleanN; i++)
                    outputs[outCount][i] = clean[i];
                outN[outCount] = cleanN;
                outCount++;
            }
        }
    }

    printf("\n  Result: %d clipped polygon(s)\n", outCount);
    for (k = 0; k < outCount; k++) {
        sprintf(name, "polygon %d", k + 1);
        printPoly(name, outputs[k], outN[k]);
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawPoly(subject, subN, LIGHTGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    colors[0] = YELLOW; colors[1] = CYAN; colors[2] = MAGENTA;
    colors[3] = GREEN;  colors[4] = LIGHTRED; colors[5] = LIGHTBLUE;
    for (k = 0; k < outCount; k++)
        drawPoly(outputs[k], outN[k], colors[k % 6]);

    for (k = 0; k < crossCount; k++) {
        Pt p = list[crosses[k].seq].p;
        setcolor(crosses[k].entry ? GREEN : RED);
        circle(roundI(p.x), roundI(p.y), 4);
    }

    setcolor(WHITE);
    text(10, 8, "Weiler-Atherton: GRAY subject, colored clipped parts");
    text(10, 26, "GREEN circle = ENTRY, RED circle = EXIT");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
