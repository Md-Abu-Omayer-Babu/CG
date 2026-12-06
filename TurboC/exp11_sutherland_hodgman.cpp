/* Exp 11 - Sutherland-Hodgman polygon clipping.  Clips against the left,
 *          right, bottom and top window edges and prints the vertex list
 *          after every stage.
 *
 * Turbo C++ 3.00 version.  Uses fixed-size arrays, no STL.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXP 80
#define LEFT   0
#define RIGHT  1
#define BOTTOM 2
#define TOP    3

struct Pt { double x, y; };

Pt poly[MAXP], result[MAXP], temp[MAXP];

int xmin = 150, ymin = 110, xmax = 490, ymax = 370;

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

const char *edgeName(int e) {
    if (e == LEFT)   return "LEFT   (x >= xmin)";
    if (e == RIGHT)  return "RIGHT  (x <= xmax)";
    if (e == BOTTOM) return "BOTTOM (y <= ymax)";
    return "TOP    (y >= ymin)";
}

int inside(Pt p, int edge) {
    if (edge == LEFT)   return (p.x >= xmin);
    if (edge == RIGHT)  return (p.x <= xmax);
    if (edge == BOTTOM) return (p.y <= ymax);
    return (p.y >= ymin);
}

Pt intersection(Pt a, Pt b, int edge) {
    double t;
    Pt p;

    if (edge == LEFT) {
        t = (xmin - a.x) / (b.x - a.x);
    } else if (edge == RIGHT) {
        t = (xmax - a.x) / (b.x - a.x);
    } else if (edge == BOTTOM) {
        t = (ymax - a.y) / (b.y - a.y);
    } else {
        t = (ymin - a.y) / (b.y - a.y);
    }

    p.x = a.x + t * (b.x - a.x);
    p.y = a.y + t * (b.y - a.y);
    return p;
}

int clipOneEdge(Pt in[], int inN, Pt out[], int edge) {
    int i, outN, aIn, bIn;
    Pt a, b;

    outN = 0;
    for (i = 0; i < inN; i++) {
        a = in[i];
        b = in[(i + 1) % inN];
        aIn = inside(a, edge);
        bIn = inside(b, edge);

        if (aIn && outN < MAXP) out[outN++] = a;
        if (aIn != bIn && outN < MAXP)
            out[outN++] = intersection(a, b, edge);
    }
    return outN;
}

void printList(const char *name, Pt p[], int n) {
    int i;
    printf("  %-18s (%d): ", name, n);
    for (i = 0; i < n; i++)
        printf("(%.1f,%.1f) ", p[i].x, p[i].y);
    printf("\n");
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

int main() {
    Pt def[5];
    int n, m, i, k, origN, gd, gm;
    int order[4];
    char name[48];

    printf("Clip window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = askInt("xmin", xmin);
    ymin = askInt("ymin", ymin);
    xmax = askInt("xmax", xmax);
    ymax = askInt("ymax", ymax);

    def[0].x = 80;  def[0].y = 400;
    def[1].x = 560; def[1].y = 400;
    def[2].x = 600; def[2].y = 180;
    def[3].x = 320; def[3].y = 40;
    def[4].x = 40;  def[4].y = 180;

    n = askInt("Number of polygon vertices", 5);
    if (n < 3) n = 3;
    if (n > MAXP / 2) n = MAXP / 2;

    for (i = 0; i < n; i++) {
        if (i < 5) poly[i] = def[i];
        else       poly[i] = def[0];
        sprintf(name, "  vertex %d x", i + 1);
        poly[i].x = ask(name, poly[i].x);
        sprintf(name, "  vertex %d y", i + 1);
        poly[i].y = ask(name, poly[i].y);
    }

    origN = n;

    printf("\n  Sutherland-Hodgman vertex lists\n");
    printf("  ------------------------------------------------------------\n");
    printList("Initial", poly, n);

    for (i = 0; i < n; i++) result[i] = poly[i];

    order[0] = LEFT; order[1] = RIGHT; order[2] = BOTTOM; order[3] = TOP;

    for (k = 0; k < 4; k++) {
        m = clipOneEdge(result, n, temp, order[k]);
        for (i = 0; i < m; i++) result[i] = temp[i];
        n = m;
        sprintf(name, "After %s", edgeName(order[k]));
        printList(name, result, n);
    }

    if (n == 0)
        printf("\n  The polygon is completely outside the window.\n");

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawPoly(poly, origN, LIGHTGRAY);
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);
    drawPoly(result, n, YELLOW);

    setcolor(WHITE);
    text(10, 8, "Sutherland-Hodgman: GRAY subject, YELLOW clipped");
    text(10, 26, "Vertex list after each stage printed on the console");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
