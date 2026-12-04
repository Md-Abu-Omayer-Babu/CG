// Exp 16 - Z-buffer (depth buffer) hidden surface removal
#include <graphics.h>
#include <conio.h>
#include <math.h>

struct P3 { double x, y, z; };

float zbuf[640 * 480];          // depth of every screen pixel

P3 redTri[3]  = {{-170, -110, -70}, {150, -130, 50}, {10, 150, 90}};
P3 cyanTri[3] = {{-150, 110, 60}, {170, 90, -60}, {0, -160, -90}};

void fillTriangle(P3 t[3], int color) {
    double x[3], y[3], z[3];

    // Project 3D to the screen (x right, y up -> y down).
    for (int i = 0; i < 3; i++) {
        x[i] = 320 + t[i].x;
        y[i] = 240 - t[i].y;
        z[i] = t[i].z;
    }

    int minx = (int)floor(fmin(x[0], fmin(x[1], x[2])));
    int maxx = (int)ceil (fmax(x[0], fmax(x[1], x[2])));
    int miny = (int)floor(fmin(y[0], fmin(y[1], y[2])));
    int maxy = (int)ceil (fmax(y[0], fmax(y[1], y[2])));

    if (minx < 0) minx = 0;
    if (miny < 0) miny = 0;
    if (maxx > 639) maxx = 639;
    if (maxy > 479) maxy = 479;

    // Denominator used by the barycentric coordinates.
    double den = (y[1] - y[2]) * (x[0] - x[2]) +
                 (x[2] - x[1]) * (y[0] - y[2]);

    for (int py = miny; py <= maxy; py++) {
        for (int px = minx; px <= maxx; px++) {
            double sx = px + 0.5, sy = py + 0.5;

            // Weights of the three triangle vertices at this pixel.
            double w0 = ((y[1] - y[2]) * (sx - x[2]) +
                         (x[2] - x[1]) * (sy - y[2])) / den;
            double w1 = ((y[2] - y[0]) * (sx - x[2]) +
                         (x[0] - x[2]) * (sy - y[2])) / den;
            double w2 = 1 - w0 - w1;

            if (w0 < 0 || w1 < 0 || w2 < 0) continue;   // outside triangle

            // Depth at this pixel, then the z-buffer test.
            double depth = w0 * z[0] + w1 * z[1] + w2 * z[2];
            int index = py * 640 + px;

            if (depth > zbuf[index]) {      // larger z is nearer
                zbuf[index] = (float)depth;
                putpixel(px, py, color);
            }
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    for (int i = 0; i < 640 * 480; i++)
        zbuf[i] = -1e30f;

    fillTriangle(redTri, RED);
    fillTriangle(cyanTri, CYAN);

    setcolor(WHITE);
    outtextxy(15, 10, "Z-buffer: two intersecting triangles");
    outtextxy(15, 450, "Press any key...");

    getch();
    closegraph();
    return 0;
}
