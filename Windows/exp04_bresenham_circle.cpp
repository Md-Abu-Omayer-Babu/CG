/*
 * Experiment 04 : Bresenham's circle drawing algorithm
 * Start : (x,y) = (0,r) , decision p = 3 - 2r
 *         p < 0  ->  p += 4x + 6
 *         p >= 0 ->  p += 4(x - y) + 10 , y--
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

void bresenhamCircle(int xc, int yc, int r, int c) {
    int x = 0, y = r;
    int p = 3 - 2 * r;
    while (x <= y) {
        plot8(xc, yc, x, y, c);
        if (p < 0) {
            p += 4 * x + 6;
        } else {
            p += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    bresenhamCircle(320, 240, 50, YELLOW);
    bresenhamCircle(320, 240, 110, CYAN);
    bresenhamCircle(320, 240, 170, GREEN);

    setcolor(WHITE);
    outtextxy(20, 20, "Bresenham circle  (p = 3 - 2r, 8-way symmetry)");
    outtextxy(20, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
