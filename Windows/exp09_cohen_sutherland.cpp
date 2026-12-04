/*
 * Experiment 09 : Cohen-Sutherland line clipping
 * Region codes: INSIDE=0, LEFT=1, RIGHT=2, BOTTOM=4, TOP=8
 * Trivial accept if code1|code2 == 0, trivial reject if code1&code2 != 0,
 * otherwise clip against one boundary and repeat.
 */
#include <graphics.h>
#include <conio.h>

const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
int xmin = 140, ymin = 100, xmax = 500, ymax = 380;

int outcode(double x, double y) {
    int c = INSIDE;
    if (x < xmin) c |= LEFT;
    else if (x > xmax) c |= RIGHT;
    if (y < ymin) c |= TOP;
    else if (y > ymax) c |= BOTTOM;
    return c;
}

void clipLine(double x1, double y1, double x2, double y2) {
    int c1 = outcode(x1, y1), c2 = outcode(x2, y2);
    while (true) {
        if (!(c1 | c2)) {                       /* completely inside */
            line((int)(x1 + 0.5), (int)(y1 + 0.5),
                 (int)(x2 + 0.5), (int)(y2 + 0.5));
            break;
        }
        if (c1 & c2) break;                     /* completely outside */

        int c = c1 ? c1 : c2;                   /* an outside endpoint */
        double x = 0, y = 0;
        if (c & TOP) {                          /* y = ymin */
            y = ymin;
            x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
        } else if (c & BOTTOM) {                /* y = ymax */
            y = ymax;
            x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
        } else if (c & RIGHT) {                 /* x = xmax */
            x = xmax;
            y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
        } else {                                /* x = xmin */
            x = xmin;
            y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
        }
        if (c == c1) { x1 = x; y1 = y; c1 = outcode(x1, y1); }
        else         { x2 = x; y2 = y; c2 = outcode(x2, y2); }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    double L[6][4] = {
        { 60,  60, 580, 440},
        { 60, 200, 580, 200},
        {300,  40, 300, 440},
        {180, 150, 450, 330},
        { 40,  40, 100,  90},
        {560,  60, 620, 120}
    };

    /* original lines */
    setcolor(DARKGRAY);
    for (int i = 0; i < 6; i++)
        line((int)L[i][0], (int)L[i][1], (int)L[i][2], (int)L[i][3]);

    /* clipping window */
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    /* clipped lines */
    setcolor(YELLOW);
    for (int i = 0; i < 6; i++)
        clipLine(L[i][0], L[i][1], L[i][2], L[i][3]);

    setcolor(WHITE);
    outtextxy(15, 10, "Cohen-Sutherland line clipping");
    outtextxy(15, 30, "WHITE window, GRAY original, YELLOW clipped");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
