// Exp 10 - Liang-Barsky line clipping
#include <graphics.h>
#include <conio.h>
#include <math.h>

int xmin = 140, ymin = 100, xmax = 500, ymax = 380;

// One boundary test: p*u <= q.  Returns false if the line is outside.
bool clipTest(double p, double q, double &u1, double &u2) {
    if (fabs(p) < 1e-9) return q >= 0;        // parallel to this boundary

    double r = q / p;
    if (p < 0) {                              // entering
        if (r > u2) return false;
        if (r > u1) u1 = r;
    } else {                                  // leaving
        if (r < u1) return false;
        if (r < u2) u2 = r;
    }
    return true;
}

void liangBarsky(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1, dy = y2 - y1;
    double u1 = 0, u2 = 1;

    if (clipTest(-dx, x1 - xmin, u1, u2) &&
        clipTest( dx, xmax - x1, u1, u2) &&
        clipTest(-dy, y1 - ymin, u1, u2) &&
        clipTest( dy, ymax - y1, u1, u2)) {

        double ax = x1 + u1 * dx, ay = y1 + u1 * dy;
        double bx = x1 + u2 * dx, by = y1 + u2 * dy;
        line((int)(ax + 0.5), (int)(ay + 0.5),
             (int)(bx + 0.5), (int)(by + 0.5));
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    double lines[5][4] = {
        { 60,  60, 580, 440},
        { 60, 200, 580, 200},
        {300,  40, 300, 440},
        {180, 150, 450, 330},
        { 40,  40,  90,  80}
    };

    setcolor(DARKGRAY);
    for (int i = 0; i < 5; i++)
        line((int)lines[i][0], (int)lines[i][1],
             (int)lines[i][2], (int)lines[i][3]);

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(YELLOW);
    for (int i = 0; i < 5; i++)
        liangBarsky(lines[i][0], lines[i][1], lines[i][2], lines[i][3]);

    setcolor(WHITE);
    outtextxy(15, 10, "Liang-Barsky: GRAY original, YELLOW clipped");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
