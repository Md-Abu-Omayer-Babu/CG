// Exp 07 - coordinate transformations: the object stays, the axes move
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

// Moving the axes by (tx,ty) subtracts (tx,ty) from every point.
void moveAxes(Pt p[], int n, double tx, double ty) {
    for (int i = 0; i < n; i++) {
        p[i].x -= tx;
        p[i].y -= ty;
    }
}

// Rotating the axes by angle A uses the inverse (minus) rotation.
void rotateAxes(Pt p[], int n, double angle) {
    double a = angle * PI / 180.0;
    double c = cos(a), s = sin(a);
    for (int i = 0; i < n; i++) {
        double x = p[i].x, y = p[i].y;
        p[i].x =  x * c + y * s;
        p[i].y = -x * s + y * c;
    }
}

// Scaling the axes by (sx,sy) divides every coordinate.
void scaleAxes(Pt p[], int n, double sx, double sy) {
    for (int i = 0; i < n; i++) {
        p[i].x /= sx;
        p[i].y /= sy;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Draw the original x and y axes.
    setcolor(DARKGRAY);
    line(20, 240, 620, 240);
    line(320, 20, 320, 460);

    Pt base[3] = {{-90, -50}, {90, -50}, {0, 80}};
    Pt a[3];

    for (int i = 0; i < 3; i++) a[i] = base[i];
    drawPoly(a, 3, WHITE);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    moveAxes(a, 3, 130, 55);
    drawPoly(a, 3, YELLOW);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    rotateAxes(a, 3, 30);
    drawPoly(a, 3, CYAN);

    for (int i = 0; i < 3; i++) a[i] = base[i];
    scaleAxes(a, 3, 1.5, 1.5);
    drawPoly(a, 3, GREEN);

    setcolor(WHITE);
    outtextxy(15, 10, "Coordinate transformations: WHITE original");
    outtextxy(15, 28, "YELLOW axes moved, CYAN rotated, GREEN scaled");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
