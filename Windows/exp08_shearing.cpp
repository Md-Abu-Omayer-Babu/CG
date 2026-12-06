// Exp 08 - shearing of a rectangle:
//          (a) x-shear, (b) y-shear, (c) combined xy-shear.
//
// The four corners and the shear factors are entered by the user.  Each
// transformation is applied with its 3x3 homogeneous matrix, the matrix is
// printed on the console, and the original and sheared shapes are drawn
// together.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct Pt { double x, y; };
struct Mat3 { double m[3][3]; };

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

Mat3 identity() {
    Mat3 r = {{{1,0,0},{0,1,0},{0,0,1}}};
    return r;
}

Pt applyMat(const Mat3& a, Pt p) {
    Pt q;
    q.x = a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2];
    q.y = a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2];
    return q;
}

void printMat(const char* name, const Mat3& a) {
    printf("%s\n", name);
    for (int i = 0; i < 3; i++)
        printf("  [ %7.3f %7.3f %7.3f ]\n",
               a.m[i][0], a.m[i][1], a.m[i][2]);
}

void drawPoly(const Pt p[], int n, int color) {
    setcolor(color);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        line(320 + (int)lround(p[i].x), 240 - (int)lround(p[i].y),
             320 + (int)lround(p[j].x), 240 - (int)lround(p[j].y));
    }
}

void printPoly(const char* name, const Pt p[], int n) {
    printf("%s: ", name);
    for (int i = 0; i < n; i++) printf("(%.1f, %.1f) ", p[i].x, p[i].y);
    printf("\n");
}

int main() {
    Pt base[4] = {{-100, -60}, {100, -60}, {100, 60}, {-100, 60}};

    printf("Rectangle corners (x y).  Press Enter to keep a default.\n");
    for (int i = 0; i < 4; i++) {
        char label[32];
        snprintf(label, sizeof(label), "  corner %d x", i + 1);
        base[i].x = ask(label, base[i].x);
        snprintf(label, sizeof(label), "  corner %d y", i + 1);
        base[i].y = ask(label, base[i].y);
    }

    double shx = ask("x-shear factor shx", 0.6);
    double shy = ask("y-shear factor shy", 0.4);

    Mat3 X = identity();  X.m[0][1] = shx;   // x' = x + shx*y
    Mat3 Y = identity();  Y.m[1][0] = shy;   // y' = y + shy*x
    Mat3 XY = identity(); XY.m[0][1] = shx; XY.m[1][0] = shy;

    Pt sx[4], sy[4], sxy[4];
    for (int i = 0; i < 4; i++) {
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

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    drawPoly(base, 4, WHITE);
    drawPoly(sx,   4, YELLOW);
    drawPoly(sy,   4, CYAN);
    drawPoly(sxy,  4, GREEN);

    setcolor(WHITE);
    outtextxy(10, 8,  "WHITE original");
    setcolor(YELLOW); outtextxy(10, 26, "YELLOW x-shear");
    setcolor(CYAN);   outtextxy(10, 44, "CYAN y-shear");
    setcolor(GREEN);  outtextxy(10, 62, "GREEN xy-shear");
    setcolor(WHITE);  outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
