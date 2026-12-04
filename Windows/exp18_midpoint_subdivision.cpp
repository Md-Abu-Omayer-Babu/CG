// Exp 18 - midpoint subdivision line clipping
#include <graphics.h>
#include <conio.h>

const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
int xmin = 160, ymin = 120, xmax = 480, ymax = 360;

int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin) code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

void subdivide(double x1, double y1, double x2, double y2, int depth) {
    int c1 = outcode(x1, y1);
    int c2 = outcode(x2, y2);

    if ((c1 | c2) == 0) {                 // both inside: draw this piece
        line((int)(x1 + 0.5), (int)(y1 + 0.5),
             (int)(x2 + 0.5), (int)(y2 + 0.5));
        return;
    }
    if ((c1 & c2) != 0) return;           // both outside one side: reject
    if (depth >= 12) return;              // small enough

    // Split at the midpoint and try both halves.
    double mx = (x1 + x2) / 2;
    double my = (y1 + y2) / 2;
    subdivide(x1, y1, mx, my, depth + 1);
    subdivide(mx, my, x2, y2, depth + 1);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    double lines[4][4] = {
        { 60,  60, 580, 440},
        { 60, 200, 580, 200},
        {300,  40, 300, 440},
        {180, 150, 450, 330}
    };

    setcolor(DARKGRAY);
    for (int i = 0; i < 4; i++)
        line((int)lines[i][0], (int)lines[i][1],
             (int)lines[i][2], (int)lines[i][3]);

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(YELLOW);
    for (int i = 0; i < 4; i++)
        subdivide(lines[i][0], lines[i][1], lines[i][2], lines[i][3], 0);

    setcolor(WHITE);
    outtextxy(15, 10, "Midpoint subdivision clipping: YELLOW result");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
