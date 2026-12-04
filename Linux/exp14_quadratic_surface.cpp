/*
 * Experiment 14 : Quadratic surface equation
 * Hyperbolic paraboloid:  z = (x^2 - y^2) / 80
 * Drawn as a wireframe (lines of constant x and constant y) using an
 * isometric-style projection:
 *   screenX = 320 + (x - y)
 *   screenY = 240 + (x + y)*0.45 - z*0.9
 */
#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    /* lines of constant y, x varies */
    setcolor(CYAN);
    for (int y = -100; y <= 100; y += 10) {
        int px = 0, py = 0;
        bool first = true;
        for (int x = -100; x <= 100; x += 5) {
            double z = (x * x - y * y) / 80.0;
            int sx = 320 + (int)((x - y) * 1.0);
            int sy = 240 + (int)((x + y) * 0.45 - z * 0.9);
            if (!first) line(px, py, sx, sy);
            px = sx; py = sy; first = false;
        }
    }

    /* lines of constant x, y varies */
    setcolor(GREEN);
    for (int x = -100; x <= 100; x += 10) {
        int px = 0, py = 0;
        bool first = true;
        for (int y = -100; y <= 100; y += 5) {
            double z = (x * x - y * y) / 80.0;
            int sx = 320 + (int)((x - y) * 1.0);
            int sy = 240 + (int)((x + y) * 0.45 - z * 0.9);
            if (!first) line(px, py, sx, sy);
            px = sx; py = sy; first = false;
        }
    }

    setcolor(WHITE);
    outtextxy(15, 10, "Quadratic surface: z = (x^2 - y^2) / 80");
    outtextxy(15, 30, "CYAN: constant y, GREEN: constant x");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
