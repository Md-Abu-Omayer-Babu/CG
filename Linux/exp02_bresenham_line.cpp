/*
 * Experiment 02 : Bresenham's line drawing algorithm (general, all octants)
 * Decision : err = dx - dy ;  e2 = 2*err
 *            if (e2 > -dy) { err -= dy; x += sx; }
 *            if (e2 <  dx) { err += dx; y += sy; }
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>

void bresenham(int x1, int y1, int x2, int y2, int c) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while (true) {
        putpixel(x1, y1, c);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int cx = 320, cy = 240;
    int px[8] = {140, 180, 320, 460, 500, 460, 320, 180};
    int py[8] = {240, 100,  60, 100, 240, 380, 420, 380};
    int col[8] = {YELLOW, CYAN, GREEN, LIGHTRED,
                  LIGHTBLUE, LIGHTGREEN, LIGHTMAGENTA, WHITE};

    for (int i = 0; i < 8; i++)
        bresenham(cx, cy, px[i], py[i], col[i]);

    setcolor(WHITE);
    outtextxy(20, 20, "Bresenham line algorithm - all 8 octants");
    outtextxy(20, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
