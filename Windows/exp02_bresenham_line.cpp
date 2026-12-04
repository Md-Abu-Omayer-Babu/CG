// Exp 02 - Bresenham line algorithm (works in all octants)
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>

void bresenham(int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        putpixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    bresenham(80, 380, 560, 120, YELLOW);
    bresenham(120, 80, 520, 400, CYAN);

    setcolor(WHITE);
    outtextxy(20, 20, "Bresenham line - all octants");
    outtextxy(20, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
