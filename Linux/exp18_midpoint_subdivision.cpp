/*
 * Experiment 18 : Midpoint subdivision line clipping
 * Uses Cohen-Sutherland outcodes.  If a line cannot be accepted or
 * rejected, it is divided at its midpoint and each half is processed
 * recursively.  The accepted pieces lie inside the window.
 */
#include <graphics.h>
#include <conio.h>

const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
int xmin = 160, ymin = 120, xmax = 480, ymax = 360;

int outcode(double x, double y) {
    int c = INSIDE;
    if (x < xmin) c |= LEFT;
    else if (x > xmax) c |= RIGHT;
    if (y < ymin) c |= TOP;
    else if (y > ymax) c |= BOTTOM;
    return c;
}

void subdivide(double x1, double y1, double x2, double y2, int depth) {
    int c1 = outcode(x1, y1), c2 = outcode(x2, y2);

    if (!(c1 | c2)) {                       /* both inside -> draw */
        line((int)(x1 + 0.5), (int)(y1 + 0.5),
             (int)(x2 + 0.5), (int)(y2 + 0.5));
        return;
    }
    if (c1 & c2) return;                    /* both outside same side */
    if (depth >= 12) return;                /* good enough */

    double mx = (x1 + x2) / 2.0;
    double my = (y1 + y2) / 2.0;
    subdivide(x1, y1, mx, my, depth + 1);
    subdivide(mx, my, x2, y2, depth + 1);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    double L[5][4] = {
        { 60,  60, 580, 440},
        { 60, 200, 580, 200},
        {300,  40, 300, 440},
        {180, 150, 450, 330},
        { 40,  40, 100,  90}
    };

    setcolor(DARKGRAY);
    for (int i = 0; i < 5; i++)
        line((int)L[i][0], (int)L[i][1], (int)L[i][2], (int)L[i][3]);

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(YELLOW);
    for (int i = 0; i < 5; i++)
        subdivide(L[i][0], L[i][1], L[i][2], L[i][3], 0);

    setcolor(WHITE);
    outtextxy(15, 10, "Midpoint subdivision line clipping");
    outtextxy(15, 30, "GRAY original, WHITE window, YELLOW clipped");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
