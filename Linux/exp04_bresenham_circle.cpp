// Exp 04 - Bresenham circle algorithm, p = 3 - 2r
#include <graphics.h>
#include <conio.h>

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);  putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);  putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);  putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);  putpixel(xc - y, yc - x, color);
}

void bresenhamCircle(int xc, int yc, int r, int color) {
    int x = 0, y = r;
    int p = 3 - 2 * r;

    while (x <= y) {
        plot8(xc, yc, x, y, color);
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

    bresenhamCircle(320, 240, 140, YELLOW);

    setcolor(WHITE);
    outtextxy(20, 20, "Bresenham circle (p = 3 - 2r)");
    outtextxy(20, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
