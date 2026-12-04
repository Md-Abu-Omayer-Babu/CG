/*
 * Experiment 17 : Scan-line polygon filling
 * For each scan line y:
 *   1. find all polygon edges crossing y,
 *   2. compute the x intersection,
 *   3. sort the x values and fill between pairs (x0,x1), (x2,x3), ...
 */
#include <graphics.h>
#include <conio.h>
#include <vector>
#include <algorithm>

using namespace std;

struct Pt { double x, y; };

Pt poly[10] = {
    {320,  50}, {390, 180}, {540, 140}, {455, 265}, {520, 410},
    {320, 330}, {120, 410}, {185, 265}, {100, 140}, {250, 180}
};
int n = 10;

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    /* find vertical extent */
    int ymin = 480, ymax = 0;
    for (int i = 0; i < n; i++) {
        if (poly[i].y < ymin) ymin = (int)poly[i].y;
        if (poly[i].y > ymax) ymax = (int)poly[i].y;
    }

    /* fill */
    setcolor(YELLOW);
    for (int y = ymin; y <= ymax; y++) {
        vector<double> xs;
        for (int i = 0; i < n; i++) {
            Pt a = poly[i], b = poly[(i + 1) % n];
            if ((a.y <= y && b.y > y) || (b.y <= y && a.y > y)) {
                double x = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y);
                xs.push_back(x);
            }
        }
        sort(xs.begin(), xs.end());
        for (int k = 0; k + 1 < (int)xs.size(); k += 2) {
            line((int)(xs[k] + 0.5), y, (int)(xs[k + 1] + 0.5), y);
        }
    }

    /* outline */
    setcolor(WHITE);
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        line((int)poly[i].x, (int)poly[i].y,
             (int)poly[j].x, (int)poly[j].y);
    }

    outtextxy(15, 10, "Scan-line polygon filling");
    outtextxy(15, 30, "WHITE outline, YELLOW filled interior");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
