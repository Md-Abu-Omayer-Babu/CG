/*
 * Experiment 01 : Line drawing using the direct line equation and DDA
 * Formula : y = m*x + c ,  m = dy/dx
 *           DDA: x += dx/steps , y += dy/steps , steps = max(|dx|,|dy|)
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

/* Direct equation method (used when |m| <= 1, i.e. x is the driving axis) */
void directLine(int x1, int y1, int x2, int y2, int c) {
    if (x1 > x2) {                    /* make x1 the left endpoint */
        int t = x1; x1 = x2; x2 = t;
        t = y1; y1 = y2; y2 = t;
    }
    if (x1 == x2) {                   /* vertical line */
        int lo = (y1 < y2) ? y1 : y2, hi = (y1 < y2) ? y2 : y1;
        for (int y = lo; y <= hi; y++) putpixel(x1, y, c);
        return;
    }
    int dx = x2 - x1, dy = y2 - y1;
    float m = (float)dy / dx;
    for (int x = x1; x <= x2; x++) {
        int y = (int)(y1 + m * (x - x1) + 0.5);
        putpixel(x, y, c);
    }
}

/* Digital Differential Analyser */
void ddaLine(int x1, int y1, int x2, int y2, int c) {
    int dx = x2 - x1, dy = y2 - y1;
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    if (steps == 0) { putpixel(x1, y1, c); return; }
    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;
    float x = x1, y = y1;
    for (int i = 0; i <= steps; i++) {
        putpixel((int)(x + 0.5), (int)(y + 0.5), c);
        x += xInc;
        y += yInc;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    directLine(80, 400, 560, 80, YELLOW);
    ddaLine(80, 80, 560, 400, CYAN);

    setcolor(YELLOW);
    outtextxy(20, 20, "Direct line equation  y = mx + c");
    setcolor(CYAN);
    outtextxy(20, 40, "DDA algorithm");
    setcolor(WHITE);
    outtextxy(20, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
