// Exp 08 - shearing along X, along Y, and along both axes
#include <graphics.h>
#include <conio.h>

struct Pt { double x, y; };

void drawPoly(Pt p[], int n, int color) {
    setcolor(color);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        line(320 + (int)(p[i].x + 0.5), 240 - (int)(p[i].y + 0.5),
             320 + (int)(p[j].x + 0.5), 240 - (int)(p[j].y + 0.5));
    }
}

void shearX(Pt p[], int n, double shx) {
    for (int i = 0; i < n; i++)
        p[i].x += shx * p[i].y;
}

void shearY(Pt p[], int n, double shy) {
    for (int i = 0; i < n; i++)
        p[i].y += shy * p[i].x;
}

void shearXY(Pt p[], int n, double shx, double shy) {
    for (int i = 0; i < n; i++) {
        double x = p[i].x, y = p[i].y;
        p[i].x = x + shx * y;
        p[i].y = y + shy * x;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    Pt base[4] = {{-110, -70}, {110, -70}, {110, 70}, {-110, 70}};
    Pt a[4];

    for (int i = 0; i < 4; i++) a[i] = base[i];
    drawPoly(a, 4, WHITE);

    for (int i = 0; i < 4; i++) a[i] = base[i];
    shearX(a, 4, 0.6);
    drawPoly(a, 4, YELLOW);

    for (int i = 0; i < 4; i++) a[i] = base[i];
    shearY(a, 4, 0.6);
    drawPoly(a, 4, CYAN);

    for (int i = 0; i < 4; i++) a[i] = base[i];
    shearXY(a, 4, 0.6, 0.6);
    drawPoly(a, 4, GREEN);

    setcolor(WHITE);
    outtextxy(15, 10, "Shearing: WHITE original, YELLOW X, CYAN Y, GREEN XY");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
