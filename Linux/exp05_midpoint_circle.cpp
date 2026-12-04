/*
 * Experiment 05 : Midpoint circle drawing algorithm
 * Start : (x,y) = (0,r) , decision p = 1 - r
 *         p < 0  ->  p += 2x + 3
 *         p >= 0 ->  p += 2(x - y) + 5 , y--
 *         x++ every step, plot 8 symmetric points
 */
#include <graphics.h>
#include <conio.h>

void plot8(int xc, int yc, int x, int y, int c) {
    putpixel(xc + x, yc + y, c); putpixel(xc - x, yc + y, c);
    putpixel(xc + x, yc - y, c); putpixel(xc - x, yc - y, c);
    putpixel(xc + y, yc + x, c); putpixel(xc - y, yc + x, c);
    putpixel(xc + y, yc - x, c); putpixel(xc - y, yc - x, c);
}

void midpointCircle(int xc, int yc, int r, int c) {
    int x = 0, y = r;
    int p = 1 - r;
    while (x <= y) {
        plot8(xc, yc, x, y, c);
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

    midpointCircle(320, 240, 50, YELLOW);
    midpointCircle(320, 240, 110, CYAN);
    midpointCircle(320, 240, 170, GREEN);

    setcolor(WHITE);
    outtextxy(20, 20, "Midpoint circle  (p = 1 - r, 8-way symmetry)");
    outtextxy(20, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
