/*
 * Experiment 13 : Curve design using blending functions
 * Cubic Bezier curve with Bernstein blending functions:
 *   B(t) = (1-t)^3 P0 + 3(1-t)^2 t P1 + 3(1-t)t^2 P2 + t^3 P3
 * The four Bernstein functions are the blending functions.
 */
#include <graphics.h>
#include <conio.h>

struct Pt { double x, y; };

Pt P[4] = {{70, 400}, {170, 70}, {470, 70}, {570, 400}};

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    /* control polygon */
    setcolor(DARKGRAY);
    for (int i = 0; i < 3; i++)
        line((int)P[i].x, (int)P[i].y, (int)P[i + 1].x, (int)P[i + 1].y);

    /* Bezier curve */
    setcolor(YELLOW);
    for (double t = 0; t <= 1.0; t += 0.0005) {
        double u = 1 - t;
        double b0 = u * u * u;
        double b1 = 3 * u * u * t;
        double b2 = 3 * u * t * t;
        double b3 = t * t * t;
        double x = b0 * P[0].x + b1 * P[1].x + b2 * P[2].x + b3 * P[3].x;
        double y = b0 * P[0].y + b1 * P[1].y + b2 * P[2].y + b3 * P[3].y;
        putpixel((int)(x + 0.5), (int)(y + 0.5), YELLOW);
    }

    /* control points */
    setcolor(WHITE);
    for (int i = 0; i < 4; i++) circle((int)P[i].x, (int)P[i].y, 4);

    outtextxy(15, 10, "Bezier curve from Bernstein blending functions");
    outtextxy(15, 30, "B(t)=sum C(n,i) t^i (1-t)^(n-i) Pi");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
