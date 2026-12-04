// Exp 13 - cubic Bezier curve from Bernstein blending functions
#include <graphics.h>
#include <conio.h>

struct Pt { double x, y; };

Pt p[4] = {{70, 400}, {170, 70}, {470, 70}, {570, 400}};

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Control polygon
    setcolor(DARKGRAY);
    for (int i = 0; i < 3; i++)
        line((int)p[i].x, (int)p[i].y,
             (int)p[i + 1].x, (int)p[i + 1].y);

    // B(t) = b0*P0 + b1*P1 + b2*P2 + b3*P3
    setcolor(YELLOW);
    for (double t = 0; t <= 1.0; t += 0.001) {
        double u = 1 - t;
        double b0 = u * u * u;
        double b1 = 3 * u * u * t;
        double b2 = 3 * u * t * t;
        double b3 = t * t * t;

        double x = b0 * p[0].x + b1 * p[1].x + b2 * p[2].x + b3 * p[3].x;
        double y = b0 * p[0].y + b1 * p[1].y + b2 * p[2].y + b3 * p[3].y;
        putpixel((int)(x + 0.5), (int)(y + 0.5), YELLOW);
    }

    // Control points
    setcolor(WHITE);
    for (int i = 0; i < 4; i++)
        circle((int)p[i].x, (int)p[i].y, 4);

    outtextxy(15, 10, "Bezier curve from Bernstein blending functions");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
