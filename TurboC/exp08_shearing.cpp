/* Exp 08 - shearing of a rectangle: x-shear, y-shear, combined xy-shear.
 *          Prints each 3x3 matrix and draws the original and sheared shapes.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Pt { double x, y; };
struct Mat3 { double m[3][3]; };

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

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

Mat3 identity() {
    Mat3 r;
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            r.m[i][j] = (i == j) ? 1.0 : 0.0;
    return r;
}

Pt applyMat(const Mat3 &a, Pt p) {
    Pt q;
    q.x = a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2];
    q.y = a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2];
    return q;
}

void printMat(const char *name, const Mat3 &a) {
    int i;
    printf("%s\n", name);
    for (i = 0; i < 3; i++)
        printf("  [ %7.3f %7.3f %7.3f ]\n",
               a.m[i][0], a.m[i][1], a.m[i][2]);
}

void drawPoly(Pt p[], int n, int color) {
    int i, j;
    setcolor(color);
    for (i = 0; i < n; i++) {
        j = (i + 1) % n;
        line(320 + roundI(p[i].x), 240 - roundI(p[i].y),
             320 + roundI(p[j].x), 240 - roundI(p[j].y));
    }
}

void printPoly(const char *name, Pt p[], int n) {
    int i;
    printf("%s: ", name);
    for (i = 0; i < n; i++)
        printf("(%.1f, %.1f) ", p[i].x, p[i].y);
    printf("\n");
}

int main() {
    Pt base[4], sx[4], sy[4], sxy[4];
    double shx, shy;
    Mat3 X, Y, XY;
    int i, gd, gm;
    char label[40];

    base[0].x = -100; base[0].y = -60;
    base[1].x =  100; base[1].y = -60;
    base[2].x =  100; base[2].y =  60;
    base[3].x = -100; base[3].y =  60;

    printf("Rectangle corners (x y).  Enter keeps the default.\n");
    for (i = 0; i < 4; i++) {
        sprintf(label, "  corner %d x", i + 1); base[i].x = ask(label, base[i].x);
        sprintf(label, "  corner %d y", i + 1); base[i].y = ask(label, base[i].y);
    }

    shx = ask("x-shear factor shx", 0.6);
    shy = ask("y-shear factor shy", 0.4);

    X = identity();  X.m[0][1] = shx;
    Y = identity();  Y.m[1][0] = shy;
    XY = identity(); XY.m[0][1] = shx; XY.m[1][0] = shy;

    for (i = 0; i < 4; i++) {
        sx[i]  = applyMat(X,  base[i]);
        sy[i]  = applyMat(Y,  base[i]);
        sxy[i] = applyMat(XY, base[i]);
    }

    printf("\n");
    printMat("(a) x-shear matrix [1 shx 0; 0 1 0; 0 0 1]:", X);
    printMat("(b) y-shear matrix [1 0 0; shy 1 0; 0 0 1]:", Y);
    printMat("(c) combined xy-shear matrix [1 shx 0; shy 1 0; 0 0 1]:", XY);
    printf("\n");
    printPoly("Original", base, 4);
    printPoly("x-sheared", sx, 4);
    printPoly("y-sheared", sy, 4);
    printPoly("xy-sheared", sxy, 4);

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawPoly(base, 4, WHITE);
    drawPoly(sx,   4, YELLOW);
    drawPoly(sy,   4, CYAN);
    drawPoly(sxy,  4, GREEN);

    setcolor(WHITE);  text(10, 8,  "WHITE original");
    setcolor(YELLOW); text(10, 26, "YELLOW x-shear");
    setcolor(CYAN);   text(10, 44, "CYAN y-shear");
    setcolor(GREEN);  text(10, 62, "GREEN xy-shear");
    setcolor(WHITE);  text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
