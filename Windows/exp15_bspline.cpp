/*
 * Experiment 15 : Spline interpolation with uniform cubic B-spline bases
 * For control points P[i] .. P[i+3] and t in [0,1]:
 *   B0 = (1-t)^3 / 6
 *   B1 = (3t^3 - 6t^2 + 4) / 6
 *   B2 = (-3t^3 + 3t^2 + 3t + 1) / 6
 *   B3 = t^3 / 6
 *   P(t) = B0*P[i] + B1*P[i+1] + B2*P[i+2] + B3*P[i+3]
 */
#include <graphics.h>
#include <conio.h>

struct Pt { double x, y; };

Pt cp[7] = {{60, 400}, {140, 110}, {260, 430}, {360, 90},
            {480, 380}, {560, 140}, {610, 280}};

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    /* control polygon */
    setcolor(DARKGRAY);
    for (int i = 0; i < 6; i++)
        line((int)cp[i].x, (int)cp[i].y, (int)cp[i + 1].x, (int)cp[i + 1].y);

    /* four cubic segments, each controlled by 4 points */
    setcolor(YELLOW);
    for (int i = 0; i <= 3; i++) {
        int px = 0, py = 0;
        bool first = true;
        for (double t = 0; t <= 1.0; t += 0.001) {
            double b0 = (1 - t) * (1 - t) * (1 - t) / 6.0;
            double b1 = (3 * t * t * t - 6 * t * t + 4) / 6.0;
            double b2 = (-3 * t * t * t + 3 * t * t + 3 * t + 1) / 6.0;
            double b3 = t * t * t / 6.0;
            double x = b0 * cp[i].x + b1 * cp[i + 1].x +
                       b2 * cp[i + 2].x + b3 * cp[i + 3].x;
            double y = b0 * cp[i].y + b1 * cp[i + 1].y +
                       b2 * cp[i + 2].y + b3 * cp[i + 3].y;
            if (!first) line(px, py, (int)(x + 0.5), (int)(y + 0.5));
            px = (int)(x + 0.5); py = (int)(y + 0.5); first = false;
        }
    }

    /* control points */
    setcolor(WHITE);
    for (int i = 0; i < 7; i++) circle((int)cp[i].x, (int)cp[i].y, 4);

    outtextxy(15, 10, "Uniform cubic B-spline (blending functions)");
    outtextxy(15, 30, "B0..B3 = (1-t)^3/6, (3t^3-6t^2+4)/6, ...");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
