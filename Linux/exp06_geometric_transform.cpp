// Exp 06 - geometric transformations: translation, rotation, scaling
#include <graphics.h>
#include <conio.h>
#include <math.h>

#define PI 3.14159265

struct Pt { double x, y; };

// The origin (0,0) is at screen point (320,240).
void drawPoly(Pt p[], int n, int color) {
    setcolor(color);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        line(320 + (int)(p[i].x + 0.5), 240 - (int)(p[i].y + 0.5),
             320 + (int)(p[j].x + 0.5), 240 - (int)(p[j].y + 0.5));
    }
}

void translate(Pt p[], int n, double tx, double ty) {
    for (int i = 0; i < n; i++) {
        p[i].x += tx;
        p[i].y += ty;
    }
}

void rotate(Pt p[], int n, double angle) {
    double a = angle * PI / 180.0;
    double c = cos(a), s = sin(a);
    for (int i = 0; i < n; i++) {
        double x = p[i].x, y = p[i].y;
        p[i].x = x * c - y * s;
        p[i].y = x * s + y * c;
    }
}

void scale(Pt p[], int n, double sx, double sy) {
    for (int i = 0; i < n; i++) {
        p[i].x *= sx;
        p[i].y *= sy;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    Pt base[3] = {{-120, -60}, {120, -60}, {0, 110}};
    Pt a[3];

    for (int i = 0; i < 3; i++) a[i] = base[i];
    drawPoly(a, 3, WHITE);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    translate(a, 3, 130, 40);
    drawPoly(a, 3, YELLOW);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    rotate(a, 3, 45);
    drawPoly(a, 3, CYAN);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    scale(a, 3, 1.6, 1.6);
    drawPoly(a, 3, GREEN);

    setcolor(WHITE);
    outtextxy(15, 10, "Geometric transformations: WHITE original");
    outtextxy(15, 28, "YELLOW translated, CYAN rotated, GREEN scaled");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
