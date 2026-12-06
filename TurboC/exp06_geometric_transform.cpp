/* Exp 06 - geometric transformations of a triangle using homogeneous
 *          coordinates and 3x3 matrix multiplication:
 *          translation, rotation about origin/pivot, and scaling.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979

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

Mat3 mul(const Mat3 &a, const Mat3 &b) {
    Mat3 r;
    int i, j, k;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) {
            r.m[i][j] = 0;
            for (k = 0; k < 3; k++)
                r.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    return r;
}

Pt applyMat(const Mat3 &a, Pt p) {
    Pt q;
    q.x = a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2];
    q.y = a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2];
    return q;
}

Mat3 translation(double tx, double ty) {
    Mat3 r = identity();
    r.m[0][2] = tx;
    r.m[1][2] = ty;
    return r;
}

Mat3 rotation(double deg) {
    double a, c, s;
    Mat3 r = identity();
    a = deg * PI / 180.0;
    c = cos(a);
    s = sin(a);
    r.m[0][0] =  c; r.m[0][1] = -s;
    r.m[1][0] =  s; r.m[1][1] =  c;
    return r;
}

Mat3 scaling(double sx, double sy) {
    Mat3 r = identity();
    r.m[0][0] = sx;
    r.m[1][1] = sy;
    return r;
}

void printMat(const char *name, const Mat3 &a) {
    int i;
    printf("%s\n", name);
    for (i = 0; i < 3; i++)
        printf("  [ %8.3f %8.3f %8.3f ]\n",
               a.m[i][0], a.m[i][1], a.m[i][2]);
}

void drawPoly(Pt p[], int n, int color) {
    int i, j, x1, y1, x2, y2;
    setcolor(color);
    for (i = 0; i < n; i++) {
        j = (i + 1) % n;
        x1 = 320 + roundI(p[i].x); y1 = 240 - roundI(p[i].y);
        x2 = 320 + roundI(p[j].x); y2 = 240 - roundI(p[j].y);
        line(x1, y1, x2, y2);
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
    Pt base[3], translated[3], rotOrigin[3], rotPivot[3], scaled[3];
    double tx, ty, ang, px, py, sx, sy;
    Mat3 T, R, S, Rp;
    int i, gd, gm;
    char label[40];

    base[0].x = -90; base[0].y = -60;
    base[1].x =  90; base[1].y = -60;
    base[2].x =   0; base[2].y =  90;

    printf("Triangle vertices (x y).  Enter keeps the default.\n");
    for (i = 0; i < 3; i++) {
        sprintf(label, "  vertex %d x", i + 1); base[i].x = ask(label, base[i].x);
        sprintf(label, "  vertex %d y", i + 1); base[i].y = ask(label, base[i].y);
    }

    tx  = ask("Translation tx", 110);
    ty  = ask("Translation ty", 45);
    ang = ask("Rotation angle (degrees)", 35);
    px  = ask("Pivot x", 70);
    py  = ask("Pivot y", 40);
    sx  = ask("Scale sx", 1.4);
    sy  = ask("Scale sy", 0.9);

    T  = translation(tx, ty);
    R  = rotation(ang);
    S  = scaling(sx, sy);
    Rp = mul(mul(translation(px, py), R), translation(-px, -py));

    for (i = 0; i < 3; i++) {
        translated[i] = applyMat(T,  base[i]);
        rotOrigin[i]  = applyMat(R,  base[i]);
        rotPivot[i]   = applyMat(Rp, base[i]);
        scaled[i]     = applyMat(S,  base[i]);
    }

    printf("\n");
    printMat("Translation T(tx,ty):", T);
    printMat("Rotation R(angle) about the origin:", R);
    printMat("Rotation about the pivot P: T(P) * R * T(-P):", Rp);
    printMat("Scaling S(sx,sy):", S);

    printf("\n");
    printPoly("Original", base, 3);
    printPoly("Translated", translated, 3);
    printPoly("Rotated about origin", rotOrigin, 3);
    printPoly("Rotated about pivot", rotPivot, 3);
    printPoly("Scaled", scaled, 3);

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    setcolor(DARKGRAY);
    line(20, 240, 620, 240);
    line(320, 20, 320, 460);
    setcolor(MAGENTA);
    circle(320 + roundI(px), 240 - roundI(py), 5);

    drawPoly(base,       3, WHITE);
    drawPoly(translated, 3, YELLOW);
    drawPoly(rotOrigin,  3, CYAN);
    drawPoly(rotPivot,   3, MAGENTA);
    drawPoly(scaled,     3, GREEN);

    setcolor(WHITE);  text(10, 8,  "WHITE   original");
    setcolor(YELLOW); text(10, 26, "YELLOW  translated");
    setcolor(CYAN);   text(10, 44, "CYAN    rotated about origin");
    setcolor(MAGENTA);text(10, 62, "MAGENTA rotated about pivot");
    setcolor(GREEN);  text(10, 80, "GREEN   scaled");
    setcolor(WHITE);  text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
