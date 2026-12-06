/* Exp 18 - Warnock's area-subdivision algorithm for hidden-surface removal.
 *
 * The window is classified against every polygon as DISJOINT, CONTAINED,
 * SURROUNDING or INTERSECTING.  A window surrounded by the nearest polygon
 * is filled at once; otherwise it is divided into four quadrants.  At the
 * smallest windows each pixel is depth-tested.
 *
 * Turbo C++ 3.00 version.  Fixed-size arrays, no STL.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXP 6
#define MAXV 12
#define EPS 1e-9
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

#define DISJOINT     0
#define CONTAINED    1
#define SURROUNDING  2
#define INTERSECTING 3

struct Pt { double x, y; };
struct Poly {
    Pt v[MAXV];
    int n;
    double depth;
    int color;
};

Poly polys[MAXP];
int polyCount = 0;

struct Stats {
    long disjoint, contained, surrounding, intersecting, leaves, filled;
};
struct Stats g_stats;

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

int inRect(Pt p, int l, int t, int r, int b) {
    return (p.x >= l - EPS && p.x <= r + EPS &&
            p.y >= t - EPS && p.y <= b + EPS);
}

int pointInPoly(Pt q, Poly *p) {
    int in = 0, i, j;
    for (i = 0, j = p->n - 1; i < p->n; j = i++) {
        if (((p->v[i].y > q.y) != (p->v[j].y > q.y)) &&
            (q.x < (p->v[j].x - p->v[i].x) * (q.y - p->v[i].y) /
                       (p->v[j].y - p->v[i].y) + p->v[i].x))
            in = !in;
    }
    return in;
}

double cross3(Pt a, Pt b, Pt c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int onSeg(Pt a, Pt b, Pt c) {
    return (fabs(cross3(a, b, c)) <= EPS &&
            c.x >= MIN(a.x, b.x) - EPS && c.x <= MAX(a.x, b.x) + EPS &&
            c.y >= MIN(a.y, b.y) - EPS && c.y <= MAX(a.y, b.y) + EPS);
}

int segIntersect(Pt a, Pt b, Pt c, Pt d) {
    double c1, c2, c3, c4;

    c1 = cross3(a, b, c);
    c2 = cross3(a, b, d);
    c3 = cross3(c, d, a);
    c4 = cross3(c, d, b);

    if (((c1 > EPS && c2 < -EPS) || (c1 < -EPS && c2 > EPS)) &&
        ((c3 > EPS && c4 < -EPS) || (c3 < -EPS && c4 > EPS)))
        return 1;

    if (fabs(c1) <= EPS && onSeg(a, b, c)) return 1;
    if (fabs(c2) <= EPS && onSeg(a, b, d)) return 1;
    if (fabs(c3) <= EPS && onSeg(c, d, a)) return 1;
    if (fabs(c4) <= EPS && onSeg(c, d, b)) return 1;
    return 0;
}

int classify(Poly *p, int l, int t, int r, int b) {
    int allIn, anyIn, allCorners, hit, i, k;
    Pt corner[4], a, bb;
    Pt edge[4][2];

    allIn = 1; anyIn = 0;
    for (i = 0; i < p->n; i++) {
        if (inRect(p->v[i], l, t, r, b)) anyIn = 1;
        else allIn = 0;
    }
    if (allIn && p->n > 0) { g_stats.contained++; return CONTAINED; }

    corner[0].x = l; corner[0].y = t;
    corner[1].x = r; corner[1].y = t;
    corner[2].x = r; corner[2].y = b;
    corner[3].x = l; corner[3].y = b;

    allCorners = 1;
    for (i = 0; i < 4; i++)
        if (!pointInPoly(corner[i], p)) allCorners = 0;
    if (allCorners) { g_stats.surrounding++; return SURROUNDING; }

    edge[0][0].x = l; edge[0][0].y = t;
    edge[0][1].x = r; edge[0][1].y = t;
    edge[1][0].x = r; edge[1][0].y = t;
    edge[1][1].x = r; edge[1][1].y = b;
    edge[2][0].x = r; edge[2][0].y = b;
    edge[2][1].x = l; edge[2][1].y = b;
    edge[3][0].x = l; edge[3][0].y = b;
    edge[3][1].x = l; edge[3][1].y = t;

    hit = 0;
    for (i = 0; i < p->n && !hit; i++) {
        a = p->v[i];
        bb = p->v[(i + 1) % p->n];
        for (k = 0; k < 4; k++)
            if (segIntersect(a, bb, edge[k][0], edge[k][1])) { hit = 1; break; }
    }

    if (anyIn || hit) { g_stats.intersecting++; return INTERSECTING; }
    g_stats.disjoint++;
    return DISJOINT;
}

void fillRect(int l, int t, int r, int b, int color) {
    int x, y;
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r > 639) r = 639;
    if (b > 479) b = 479;
    for (y = t; y <= b; y++)
        for (x = l; x <= r; x++) putpixel(x, y, color);
}

void warnock(int l, int t, int r, int b, int active[], int nActive) {
    int nextActive[MAXP];
    int nNext = 0, i, c, surr, best, mx, my, x, y;
    double maxDepth = -1e30;
    Pt q;

    surr = -1;
    for (i = 0; i < nActive; i++) {
        c = classify(&polys[active[i]], l, t, r, b);
        if (c != DISJOINT) {
            nextActive[nNext++] = active[i];
            if (c == SURROUNDING &&
                (surr < 0 || polys[active[i]].depth > polys[surr].depth))
                surr = active[i];
            if (polys[active[i]].depth > maxDepth)
                maxDepth = polys[active[i]].depth;
        }
    }
    if (nNext == 0) return;

    if (surr >= 0 && polys[surr].depth >= maxDepth - EPS) {
        fillRect(l, t, r, b, polys[surr].color);
        g_stats.filled++;
        return;
    }

    if (r - l <= 1 || b - t <= 1) {
        for (y = t; y <= b; y++) {
            for (x = l; x <= r; x++) {
                q.x = x + 0.5;
                q.y = y + 0.5;
                best = -1;
                for (i = 0; i < nNext; i++)
                    if (pointInPoly(q, &polys[nextActive[i]]) &&
                        (best < 0 || polys[nextActive[i]].depth > polys[best].depth))
                        best = nextActive[i];
                if (best >= 0) putpixel(x, y, polys[best].color);
            }
        }
        g_stats.leaves++;
        return;
    }

    mx = (l + r) / 2;
    my = (t + b) / 2;
    warnock(l, t, mx, my, nextActive, nNext);
    warnock(mx + 1, t, r, my, nextActive, nNext);
    warnock(l, my + 1, mx, b, nextActive, nNext);
    warnock(mx + 1, my + 1, r, b, nextActive, nNext);
}

const char *className(int c) {
    if (c == DISJOINT)    return "DISJOINT";
    if (c == CONTAINED)   return "CONTAINED";
    if (c == SURROUNDING) return "SURROUNDING";
    return "INTERSECTING";
}

int main() {
    int defN[3];
    Pt defPts[3][MAXV];
    double defDepth[3];
    int defColor[3];
    int colors[16];
    int np, nv, i, j, col, c, gd, gm;
    int all[MAXP];
    char label[40];
    Pt d;

    defN[0] = 4; defN[1] = 3; defN[2] = 5;
    defDepth[0] = 10; defDepth[1] = 20; defDepth[2] = 30;
    defColor[0] = RED; defColor[1] = CYAN; defColor[2] = YELLOW;

    defPts[0][0].x = 120; defPts[0][0].y = 120;
    defPts[0][1].x = 400; defPts[0][1].y = 120;
    defPts[0][2].x = 400; defPts[0][2].y = 360;
    defPts[0][3].x = 120; defPts[0][3].y = 360;

    defPts[1][0].x = 200; defPts[1][0].y = 60;
    defPts[1][1].x = 540; defPts[1][1].y = 260;
    defPts[1][2].x = 220; defPts[1][2].y = 420;

    defPts[2][0].x = 320; defPts[2][0].y = 140;
    defPts[2][1].x = 470; defPts[2][1].y = 240;
    defPts[2][2].x = 400; defPts[2][2].y = 400;
    defPts[2][3].x = 240; defPts[2][3].y = 400;
    defPts[2][4].x = 170; defPts[2][4].y = 240;

    colors[0] = BLACK; colors[1] = BLUE; colors[2] = GREEN; colors[3] = CYAN;
    colors[4] = RED; colors[5] = MAGENTA; colors[6] = BROWN; colors[7] = LIGHTGRAY;
    colors[8] = DARKGRAY; colors[9] = LIGHTBLUE; colors[10] = LIGHTGREEN;
    colors[11] = LIGHTCYAN; colors[12] = LIGHTRED; colors[13] = LIGHTMAGENTA;
    colors[14] = YELLOW; colors[15] = WHITE;

    np = askInt("Number of polygons", 3);
    if (np < 2) np = 2;
    if (np > MAXP) np = MAXP;

    for (i = 0; i < np; i++) {
        Poly *p;
        p = &polys[i];
        printf("Polygon %d\n", i + 1);

        nv = askInt("  number of vertices", (i < 3) ? defN[i] : 4);
        if (nv < 3) nv = 3;
        if (nv > MAXV) nv = MAXV;
        p->n = nv;

        for (j = 0; j < nv; j++) {
            if (i < 3 && j < defN[i]) d = defPts[i][j];
            else { d.x = 100 + 40 * j; d.y = 100 + 30 * j; }
            sprintf(label, "  vertex %d x", j + 1); d.x = ask(label, d.x);
            sprintf(label, "  vertex %d y", j + 1); d.y = ask(label, d.y);
            p->v[j] = d;
        }

        p->depth = ask("  depth (larger is nearer)", (i < 3) ? defDepth[i] : 10.0);
        col = askInt("  colour index 0-15", (i < 3) ? defColor[i] : YELLOW);
        if (col < 0 || col > 15) col = (i < 3) ? defColor[i] : YELLOW;
        p->color = colors[col];
    }
    polyCount = np;

    printf("\n  Root-window classification (whole 640x480 screen):\n");
    for (i = 0; i < polyCount; i++) {
        c = classify(&polys[i], 0, 0, 639, 479);
        printf("    polygon %d: depth = %g, colour = %d -> %s\n",
               i + 1, polys[i].depth, polys[i].color, className(c));
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    setbkcolor(BLACK);
    cleardevice();

    for (i = 0; i < polyCount; i++) all[i] = i;
    warnock(0, 0, 639, 479, all, polyCount);

    printf("\n  Warnock statistics:\n");
    printf("    classification calls: disjoint=%ld contained=%ld "
           "surrounding=%ld intersecting=%ld\n",
           g_stats.disjoint, g_stats.contained,
           g_stats.surrounding, g_stats.intersecting);
    printf("    windows filled directly: %ld\n", g_stats.filled);
    printf("    pixel-level leaves: %ld\n", g_stats.leaves);

    setcolor(WHITE);
    text(10, 8, "Warnock area subdivision (hidden surfaces)");
    text(10, 26, "Nearest polygon wins; see console for classification");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
