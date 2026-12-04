/*
 * Experiment 07 : Coordinate (axes) transformations
 * The object is FIXED; the coordinate system is changed, so a point's
 * new coordinates are the inverse of the axis transformation:
 *   axes translated by (tx,ty) : x' = x - tx , y' = y - ty
 *   axes rotated by A          : x' = x cosA + y sinA
 *                                y' = -x sinA + y cosA
 *   axes scaled by (sx,sy)     : x' = x / sx , y' = y / sy
 * (origin at screen point 320,240)
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>

#define PI 3.14159265358979
struct Pt { double x, y; };

void drawPoly(Pt p[], int n, int c) {
    setcolor(c);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        line(320 + (int)(p[i].x + 0.5), 240 - (int)(p[i].y + 0.5),
             320 + (int)(p[j].x + 0.5), 240 - (int)(p[j].y + 0.5));
    }
}

void axesTranslate(Pt p[], int n, double tx, double ty) {
    for (int i = 0; i < n; i++) { p[i].x -= tx; p[i].y -= ty; }
}

void axesRotate(Pt p[], int n, double deg) {
    double a = deg * PI / 180.0, c = cos(a), s = sin(a);
    for (int i = 0; i < n; i++) {
        double x = p[i].x, y = p[i].y;
        p[i].x =  x * c + y * s;
        p[i].y = -x * s + y * c;
    }
}

void axesScale(Pt p[], int n, double sx, double sy) {
    for (int i = 0; i < n; i++) { p[i].x /= sx; p[i].y /= sy; }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    /* reference axes */
    setcolor(DARKGRAY);
    line(20, 240, 620, 240);
    line(320, 20, 320, 460);

    Pt base[3] = {{-90, -50}, {90, -50}, {0, 80}};
    Pt a[3];

    for (int i = 0; i < 3; i++) a[i] = base[i];
    drawPoly(a, 3, WHITE);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    axesTranslate(a, 3, 130, 55);
    drawPoly(a, 3, YELLOW);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    axesRotate(a, 3, 30);
    drawPoly(a, 3, CYAN);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    axesScale(a, 3, 1.5, 1.5);
    drawPoly(a, 3, GREEN);

    setcolor(WHITE);   outtextxy(15, 10, "Coordinate transformations (axes move)");
    outtextxy(15, 30, "WHITE : original");
    setcolor(YELLOW);  outtextxy(15, 48, "YELLOW: axes moved (+130,+55)");
    setcolor(CYAN);    outtextxy(15, 66, "CYAN  : axes rotated 30 deg");
    setcolor(GREEN);   outtextxy(15, 84, "GREEN : axes scaled 1.5x");
    setcolor(WHITE);   outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
