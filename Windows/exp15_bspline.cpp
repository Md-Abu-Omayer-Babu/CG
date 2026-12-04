// Exp 15 - uniform cubic B-spline curve
#include <graphics.h>
#include <conio.h>

struct Pt { double x, y; };

Pt control[7] = {{60, 400}, {140, 110}, {260, 430}, {360, 90},
                 {480, 380}, {560, 140}, {610, 280}};

// One point of the curve, from 4 control points and t in [0,1].
Pt splinePoint(Pt p0, Pt p1, Pt p2, Pt p3, double t) {
    double b0 = (1 - t) * (1 - t) * (1 - t) / 6.0;
    double b1 = (3 * t * t * t - 6 * t * t + 4) / 6.0;
    double b2 = (-3 * t * t * t + 3 * t * t + 3 * t + 1) / 6.0;
    double b3 = t * t * t / 6.0;

    Pt p;
    p.x = b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x;
    p.y = b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y;
    return p;
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Control polygon
    setcolor(DARKGRAY);
    for (int i = 0; i < 6; i++)
        line((int)control[i].x, (int)control[i].y,
             (int)control[i + 1].x, (int)control[i + 1].y);

    // Four curve segments; segment i uses control points i..i+3.
    setcolor(YELLOW);
    for (int i = 0; i <= 3; i++) {
        Pt prev = splinePoint(control[i], control[i + 1],
                              control[i + 2], control[i + 3], 0);
        for (double t = 0.01; t <= 1.0; t += 0.01) {
            Pt q = splinePoint(control[i], control[i + 1],
                               control[i + 2], control[i + 3], t);
            line((int)(prev.x + 0.5), (int)(prev.y + 0.5),
                 (int)(q.x + 0.5), (int)(q.y + 0.5));
            prev = q;
        }
    }

    // Control points
    setcolor(WHITE);
    for (int i = 0; i < 7; i++)
        circle((int)control[i].x, (int)control[i].y, 4);

    outtextxy(15, 10, "Uniform cubic B-spline");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
