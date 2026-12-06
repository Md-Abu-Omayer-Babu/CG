/* Exp 17 - scan-line polygon fill using an Edge Table (ET) and an Active
 *          Edge Table (AET).
 *
 * Turbo C++ 3.00 version.  The ET is a small linked-list pool; the AET is a
 * fixed array of edge indices.  No STL.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXV 40
#define MAXE 40

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

struct Pt { double x, y; };

struct Edge {
    int ymax;
    double x;
    double invSlope;
    int next;
};

struct Pt poly[MAXV];
int n = 0;

struct Edge pool[MAXE];
int poolCount = 0;
int etHead[480];
int aet[MAXE];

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

int main() {
    Pt a, b, tmp;
    double inv;
    int i, j, k, y, ymin, ymax, yStart, yEnd, e, newN, aetN;
    int xa, xb, key, gd, gm;
    char label[40];

    poly[0].x = 320; poly[0].y = 50;
    poly[1].x = 390; poly[1].y = 180;
    poly[2].x = 540; poly[2].y = 140;
    poly[3].x = 455; poly[3].y = 265;
    poly[4].x = 520; poly[4].y = 410;
    poly[5].x = 320; poly[5].y = 330;
    poly[6].x = 120; poly[6].y = 410;
    poly[7].x = 185; poly[7].y = 265;
    poly[8].x = 100; poly[8].y = 140;
    poly[9].x = 250; poly[9].y = 180;

    n = askInt("Number of polygon vertices", 10);
    if (n < 3) n = 3;
    if (n > MAXV) n = MAXV;

    printf("Polygon vertices (x y).  Enter keeps the default.\n");
    for (i = 0; i < n; i++) {
        sprintf(label, "  vertex %d x", i + 1); poly[i].x = ask(label, poly[i].x);
        sprintf(label, "  vertex %d y", i + 1); poly[i].y = ask(label, poly[i].y);
    }

    ymin = 479; ymax = 0;
    for (i = 0; i < n; i++) {
        ymin = MIN(ymin, (int)floor(poly[i].y));
        ymax = MAX(ymax, (int)ceil(poly[i].y));
    }
    ymin = MAX(ymin, 0);
    ymax = MIN(ymax, 479);

    for (y = 0; y < 480; y++) etHead[y] = -1;
    poolCount = 0;

    printf("\n  Edge Table (ET):\n");
    for (i = 0; i < n; i++) {
        a = poly[i];
        b = poly[(i + 1) % n];
        if (fabs(a.y - b.y) < 1e-9) continue;   /* horizontal */

        if (a.y > b.y) { tmp = a; a = b; b = tmp; }
        inv = (b.x - a.x) / (b.y - a.y);
        yStart = MAX(0, (int)ceil(a.y));
        yEnd = MIN(479, (int)ceil(b.y));
        if (yStart >= yEnd) continue;

        e = poolCount++;
        pool[e].ymax = yEnd;
        pool[e].x = a.x + (yStart - a.y) * inv;
        pool[e].invSlope = inv;
        pool[e].next = etHead[yStart];
        etHead[yStart] = e;

        printf("    bucket y=%3d : ymax=%3d  x=%7.2f  1/m=%7.3f\n",
               yStart, pool[e].ymax, pool[e].x, pool[e].invSlope);
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    aetN = 0;
    setcolor(YELLOW);

    printf("\n  Sample Active Edge Tables (AET):\n");
    for (y = ymin; y <= ymax; y++) {
        for (e = etHead[y]; e != -1; e = pool[e].next)
            aet[aetN++] = e;

        newN = 0;
        for (i = 0; i < aetN; i++)
            if (pool[aet[i]].ymax > y) aet[newN++] = aet[i];
        aetN = newN;

        /* insertion sort by the current x */
        for (i = 1; i < aetN; i++) {
            key = aet[i];
            j = i - 1;
            while (j >= 0 && pool[aet[j]].x > pool[key].x) {
                aet[j + 1] = aet[j];
                j--;
            }
            aet[j + 1] = key;
        }

        if (y % 40 == 0 && aetN > 0) {
            printf("    y=%3d : ", y);
            for (i = 0; i < aetN; i++)
                printf("(x=%.1f,ymax=%d) ", pool[aet[i]].x, pool[aet[i]].ymax);
            printf("\n");
        }

        for (i = 0; i + 1 < aetN; i += 2) {
            xa = (int)ceil(pool[aet[i]].x);
            xb = (int)floor(pool[aet[i + 1]].x);
            if (xa < 0) xa = 0;
            if (xb > 639) xb = 639;
            for (k = xa; k <= xb; k++) putpixel(k, y, YELLOW);
        }

        for (i = 0; i < aetN; i++)
            pool[aet[i]].x += pool[aet[i]].invSlope;
    }

    setcolor(WHITE);
    for (i = 0; i < n; i++)
        line(roundI(poly[i].x), roundI(poly[i].y),
             roundI(poly[(i + 1) % n].x), roundI(poly[(i + 1) % n].y));

    text(10, 8, "Scan-line fill with ET and AET");
    text(10, 26, "ET and sample AET printed on the console");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
