// Exp 05 - midpoint circle algorithm, p = 1 - r
#include <graphics.h>
#include <conio.h>

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

void midpointCircle(int xc, int yc, int r, int color) {
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        plot8(xc, yc, x, y, color);
        if (p < 0) {
            p += 2 * x + 3;
        } else {
            p += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    midpointCircle(320, 240, 140, YELLOW);

    setcolor(WHITE);
    outtextxy(20, 20, "Midpoint circle (p = 1 - r)");
    outtextxy(20, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
