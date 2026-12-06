#define NOMINMAX   // keep windows.h from defining min/max macros
// Exp 16 - Z-buffer (depth-buffer) hidden-surface removal
//
// Three overlapping triangles with different depths and colours are
// rendered.  The depth and frame buffers are initialised first; for every
// pixel inside a triangle the depth is interpolated with barycentric
// coordinates and compared with the value already in the z-buffer.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct P3 { double x, y, z; };
struct Tri { P3 v[3]; int color; };

float zbuf[640 * 480];
int   fbuf[640 * 480];

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

void fillTriangle(const Tri& t) {
    double x[3], y[3], z[3];

    for (int i = 0; i < 3; i++) {
        x[i] = 320 + t.v[i].x;
        y[i] = 240 - t.v[i].y;          // screen y points down
        z[i] = t.v[i].z;
    }

    int minx = (int)floor(min(x[0], min(x[1], x[2])));
    int maxx = (int)ceil (max(x[0], max(x[1], x[2])));
    int miny = (int)floor(min(y[0], min(y[1], y[2])));
    int maxy = (int)ceil (max(y[0], max(y[1], y[2])));
    minx = max(minx, 0); miny = max(miny, 0);
    maxx = min(maxx, 639); maxy = min(maxy, 479);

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
            double w2 = 1 - w0 - w1;

            if (w0 < 0 || w1 < 0 || w2 < 0) continue;

            double depth = w0 * z[0] + w1 * z[1] + w2 * z[2];
            int index = py * 640 + px;

            if (depth > zbuf[index]) {   // larger z = nearer to the viewer
                zbuf[index] = (float)depth;
                fbuf[index] = t.color;
            }
        }
    }
}

int main() {
    const int MAXT = 10;
    Tri def[MAXT] = {
        {{{-170,-110,-70}, {150,-130, 50}, { 10, 150, 90}}, RED},
        {{{-150, 110, 60}, {170,  90,-60}, {  0,-160,-90}}, CYAN},
        {{{-120,-170, 20}, {190, -30,-40}, { 40, 180, 70}}, GREEN}
    };

    int n = (int)ask("Number of triangles", 3);
    if (n < 2) n = 2;
    if (n > MAXT) n = MAXT;

    Tri tri[MAXT];
    int colors[MAXT] = {RED, CYAN, GREEN, YELLOW, MAGENTA,
                        LIGHTRED, LIGHTBLUE, WHITE, LIGHTGREEN, LIGHTMAGENTA};

    for (int i = 0; i < n; i++) {
        printf("Triangle %d\n", i + 1);
        for (int j = 0; j < 3; j++) {
            P3 d = (i < 3) ? def[i].v[j] : P3{0, 0, 0};
            char label[48];
            snprintf(label, sizeof(label), "  vertex %d x", j + 1);
            d.x = ask(label, d.x);
            snprintf(label, sizeof(label), "  vertex %d y", j + 1);
            d.y = ask(label, d.y);
            snprintf(label, sizeof(label), "  vertex %d z", j + 1);
            d.z = ask(label, d.z);
            tri[i].v[j] = d;
        }
        tri[i].color = colors[i % MAXT];
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Initialise the depth buffer and the frame buffer.
    for (int i = 0; i < 640 * 480; i++) {
        zbuf[i] = -1e30f;
        fbuf[i] = BLACK;
    }

    for (int i = 0; i < n; i++) fillTriangle(tri[i]);

    // Copy the frame buffer to the screen.
    for (int y = 0; y < 480; y++)
        for (int x = 0; x < 640; x++)
            putpixel(x, y, fbuf[y * 640 + x]);

    setcolor(WHITE);
    outtextxy(10, 8, "Z-buffer hidden-surface removal");
    outtextxy(10, 26, "Depth interpolated per pixel; larger z is nearer");
    outtextxy(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
