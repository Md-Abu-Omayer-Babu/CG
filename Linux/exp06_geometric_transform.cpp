// Exp 06 - geometric transformations of a triangle using homogeneous
//          coordinates and 3x3 matrix multiplication:
//          (a) translation
//          (b) rotation about the origin and about an arbitrary pivot
//          (c) scaling
//
// A point is stored as the column vector [x y 1]^T and every transformation
// is a 3x3 matrix.  The original and all transformed triangles are drawn
// together, and each matrix is printed on the console.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

#define PI 3.14159265358979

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

Mat3 mul(const Mat3& a, const Mat3& b) {
    Mat3 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            r.m[i][j] = 0;
            for (int k = 0; k < 3; k++) r.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    return r;
}

Pt applyMat(const Mat3& a, Pt p) {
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
    double a = deg * PI / 180.0;
    double c = cos(a), s = sin(a);
    Mat3 r = identity();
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

void printMat(const char* name, const Mat3& a) {
    printf("%s\n", name);
    for (int i = 0; i < 3; i++)
        printf("  [ %8.3f %8.3f %8.3f ]\n",
               a.m[i][0], a.m[i][1], a.m[i][2]);
}

// Screen mapping: origin (320,240), y axis pointing up.
void drawPoly(const Pt p[], int n, int color) {
    setcolor(color);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        int x1 = 320 + (int)lround(p[i].x), y1 = 240 - (int)lround(p[i].y);
        int x2 = 320 + (int)lround(p[j].x), y2 = 240 - (int)lround(p[j].y);
        line(x1, y1, x2, y2);
    }
}

void printPoly(const char* name, const Pt p[], int n) {
    printf("%s: ", name);
    for (int i = 0; i < n; i++) printf("(%.1f, %.1f) ", p[i].x, p[i].y);
    printf("\n");
}

int main() {
    Pt base[3] = {{-90, -60}, {90, -60}, {0, 90}};

    printf("Triangle vertices (x y).  Press Enter to keep a default.\n");
    for (int i = 0; i < 3; i++) {
        char label[32];
        snprintf(label, sizeof(label), "  vertex %d x", i + 1);
        base[i].x = ask(label, base[i].x);
        snprintf(label, sizeof(label), "  vertex %d y", i + 1);
        base[i].y = ask(label, base[i].y);
    }

    double tx = ask("Translation tx", 110);
    double ty = ask("Translation ty",  45);
    double ang = ask("Rotation angle (degrees)", 35);
    double px = ask("Pivot x", 70);
    double py = ask("Pivot y", 40);
    double sx = ask("Scale sx", 1.4);
    double sy = ask("Scale sy", 0.9);

    Mat3 T  = translation(tx, ty);
    Mat3 R  = rotation(ang);
    Mat3 S  = scaling(sx, sy);
    Mat3 Rp = mul(mul(translation(px, py), R), translation(-px, -py));

    Pt translated[3], rotOrigin[3], rotPivot[3], scaled[3];
    for (int i = 0; i < 3; i++) {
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

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Reference axes and pivot.
    setcolor(DARKGRAY);
    line(20, 240, 620, 240);
    line(320, 20, 320, 460);
    setcolor(MAGENTA);
    circle(320 + (int)lround(px), 240 - (int)lround(py), 5);

    drawPoly(base,       3, WHITE);
    drawPoly(translated, 3, YELLOW);
    drawPoly(rotOrigin,  3, CYAN);
    drawPoly(rotPivot,   3, MAGENTA);
    drawPoly(scaled,     3, GREEN);

    setcolor(WHITE);
    outtextxy(10, 8,  "WHITE   original");
    setcolor(YELLOW);  outtextxy(10, 26, "YELLOW  translated");
    setcolor(CYAN);    outtextxy(10, 44, "CYAN    rotated about origin");
    setcolor(MAGENTA); outtextxy(10, 62, "MAGENTA rotated about pivot");
    setcolor(GREEN);   outtextxy(10, 80, "GREEN   scaled");
    setcolor(WHITE);   outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
