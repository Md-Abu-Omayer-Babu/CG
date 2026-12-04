/*
 * Experiment 16 : Z-buffer (depth buffer) hidden surface removal
 * For every pixel of every polygon:
 *   interpolate depth z with barycentric coordinates
 *   if (z > zbuffer[pixel])  { zbuffer[pixel] = z; putpixel(...); }
 * Larger z is nearer to the viewer.  Two intersecting triangles are drawn.
 */
#include <graphics.h>
#include <conio.h>
#include <math.h>

struct P3 { double x, y, z; };

/* z-buffer: one depth value per screen pixel */
float zbuf[640 * 480];

P3 A[3] = {{-170, -110, -70}, {150, -130, 50}, {10, 150, 90}};
P3 B[3] = {{-150, 110, 60}, {170, 90, -60}, {0, -160, -90}};

void triangleZ(P3 t[3], int color) {
    double x[3], y[3], z[3];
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

    double den = (y[1] - y[2]) * (x[0] - x[2]) +
                 (x[2] - x[1]) * (y[0] - y[2]);
    if (fabs(den) < 1e-9) return;

    for (int py = miny; py <= maxy; py++) {
        for (int px = minx; px <= maxx; px++) {
            double sx = px + 0.5, sy = py + 0.5;
            double w0 = ((y[1] - y[2]) * (sx - x[2]) +
                         (x[2] - x[1]) * (sy - y[2])) / den;
            double w1 = ((y[2] - y[0]) * (sx - x[2]) +
                         (x[0] - x[2]) * (sy - y[2])) / den;
            double w2 = 1.0 - w0 - w1;
            if (w0 < -1e-9 || w1 < -1e-9 || w2 < -1e-9) continue;

            double zz = w0 * z[0] + w1 * z[1] + w2 * z[2];
            int idx = py * 640 + px;
            if (zz > zbuf[idx]) {
                zbuf[idx] = (float)zz;
                putpixel(px, py, color);
            }
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    for (int i = 0; i < 640 * 480; i++) zbuf[i] = -1e30f;

    triangleZ(A, RED);
    triangleZ(B, CYAN);

    setcolor(WHITE);
    outtextxy(15, 10, "Z-buffer algorithm - two intersecting triangles");
    setcolor(RED);
    outtextxy(15, 30, "RED triangle A");
    setcolor(CYAN);
    outtextxy(15, 48, "CYAN triangle B");
    setcolor(WHITE);
    outtextxy(15, 66, "Nearer z is drawn (z-buffer test)");
    outtextxy(15, 450, "Press any key to exit...");

    getch();
    closegraph();
    return 0;
}
