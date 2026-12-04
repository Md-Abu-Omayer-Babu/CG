// Exp 14 - quadratic surface z = (x^2 - y^2)/80 as a wireframe
#include <graphics.h>
#include <conio.h>

// Simple isometric-style projection to the screen.
void project(double x, double y, double z, int &sx, int &sy) {
    sx = 320 + (int)(x - y);
    sy = 240 + (int)((x + y) * 0.45 - z * 0.9);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Lines of constant y, x changes.
    setcolor(CYAN);
    for (int y = -100; y <= 100; y += 10) {
        int px = 0, py = 0;
        bool first = true;
        for (int x = -100; x <= 100; x += 5) {
            double z = (x * x - y * y) / 80.0;
            int sx, sy;
            project(x, y, z, sx, sy);
            if (!first) line(px, py, sx, sy);
            px = sx;
            py = sy;
            first = false;
        }
    }

    // Lines of constant x, y changes.
    setcolor(GREEN);
    for (int x = -100; x <= 100; x += 10) {
        int px = 0, py = 0;
        bool first = true;
        for (int y = -100; y <= 100; y += 5) {
            double z = (x * x - y * y) / 80.0;
            int sx, sy;
            project(x, y, z, sx, sy);
            if (!first) line(px, py, sx, sy);
            px = sx;
            py = sy;
            first = false;
        }
    }

    setcolor(WHITE);
    outtextxy(15, 10, "Quadratic surface: z = (x^2 - y^2)/80");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
