// Exp 17 - scan-line polygon filling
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

    int ymin = 480, ymax = 0;
    for (int i = 0; i < n; i++) {
        if (poly[i].y < ymin) ymin = (int)poly[i].y;
        if (poly[i].y > ymax) ymax = (int)poly[i].y;
    }

    // Fill one scan line at a time.
    setcolor(YELLOW);
    for (int y = ymin; y <= ymax; y++) {
        vector<double> xs;

        // Find every polygon edge that crosses this scan line.
        for (int i = 0; i < n; i++) {
            Pt a = poly[i];
            Pt b = poly[(i + 1) % n];
            if ((a.y <= y && b.y > y) || (b.y <= y && a.y > y)) {
                double x = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y);
                xs.push_back(x);
            }
        }

        // Sort the crossings, then fill between pairs.
        sort(xs.begin(), xs.end());
        for (int k = 0; k + 1 < (int)xs.size(); k += 2)
            line((int)(xs[k] + 0.5), y, (int)(xs[k + 1] + 0.5), y);
    }

    // Outline
    setcolor(WHITE);
    for (int i = 0; i < n; i++)
        line((int)poly[i].x, (int)poly[i].y,
             (int)poly[(i + 1) % n].x, (int)poly[(i + 1) % n].y);

    outtextxy(15, 10, "Scan-line filled polygon");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
