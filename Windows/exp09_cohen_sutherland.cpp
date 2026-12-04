// Exp 09 - Cohen-Sutherland line clipping
#include <graphics.h>
#include <conio.h>

const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
int xmin = 140, ymin = 100, xmax = 500, ymax = 380;

// Build the 4-bit region code of a point.
int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin) code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

void clipLine(double x1, double y1, double x2, double y2) {
    int c1 = outcode(x1, y1);
    int c2 = outcode(x2, y2);

    while (true) {
        if ((c1 | c2) == 0) {                 // both inside: accept
            line((int)(x1 + 0.5), (int)(y1 + 0.5),
                 (int)(x2 + 0.5), (int)(y2 + 0.5));
            break;
        }
        if ((c1 & c2) != 0) break;            // both outside one side: reject

        int c = c1 ? c1 : c2;                 // choose an outside endpoint
        double x = 0, y = 0;

        if (c & TOP) {                        // meet y = ymin
            y = ymin;
            x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
        } else if (c & BOTTOM) {              // meet y = ymax
            y = ymax;
            x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
        } else if (c & RIGHT) {               // meet x = xmax
            x = xmax;
            y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
        } else {                              // meet x = xmin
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

    double lines[5][4] = {
        { 60,  60, 580, 440},       // diagonal through the window
        { 60, 200, 580, 200},       // horizontal
        {300,  40, 300, 440},       // vertical
        {180, 150, 450, 330},       // completely inside
        { 40,  40,  90,  80}        // completely outside
    };

    setcolor(DARKGRAY);
    for (int i = 0; i < 5; i++)
        line((int)lines[i][0], (int)lines[i][1],
             (int)lines[i][2], (int)lines[i][3]);

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(YELLOW);
    for (int i = 0; i < 5; i++)
        clipLine(lines[i][0], lines[i][1], lines[i][2], lines[i][3]);

    setcolor(WHITE);
    outtextxy(15, 10, "Cohen-Sutherland: GRAY original, YELLOW clipped");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
