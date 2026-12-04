// Exp 01 - line by direct equation y = mx + c and by DDA
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>

void directLine(int x1, int y1, int x2, int y2, int color) {
    float m = (float)(y2 - y1) / (x2 - x1);
    for (int x = x1; x <= x2; x++) {
        int y = (int)(y1 + m * (x - x1) + 0.5);
        putpixel(x, y, color);
    }
}

void ddaLine(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1, dy = y2 - y1;
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;
    float x = x1, y = y1;

    for (int i = 0; i <= steps; i++) {
        putpixel((int)(x + 0.5), (int)(y + 0.5), color);
        x += xInc;
        y += yInc;
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    directLine(80, 300, 560, 100, YELLOW);
    ddaLine(80, 380, 560, 180, CYAN);

    setcolor(YELLOW);
    outtextxy(20, 20, "Direct: y = mx + c");
    setcolor(CYAN);
    outtextxy(20, 40, "DDA");
    setcolor(WHITE);
    outtextxy(20, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
