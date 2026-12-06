// Exp 14 - sphere, ellipsoid and paraboloid as parametric wireframes
//
// Sphere     : x = r sin(phi) cos(theta), y = r sin(phi) sin(theta), z = r cos(phi)
// Ellipsoid  : x = a sin(phi) cos(theta), y = b sin(phi) sin(theta), z = c cos(phi)
// Paraboloid : x = a phi cos(theta),      y = b phi sin(theta),      z = h phi^2
//
// theta is the longitude and phi the latitude (or the radial parameter for
// the paraboloid).  An orthographic isometric projection is used.
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

#define PI 3.14159265358979

static double ask(const char* label, double def) {
    cout << label << " [" << def << "]: " << flush;
    string s;
    if (!getline(cin, s) || s.empty()) return def;
    stringstream ss(s);
    double v;
    return (ss >> v) ? v : def;
}

// Orthographic isometric projection: z is up, x/y are the ground axes.
void project(double x, double y, double z, int cx, int cy, int& sx, int& sy) {
    sx = cx + (int)lround((x - y) * 0.8660254);
    sy = cy + (int)lround((x + y) * 0.5 - z);
}

void drawSphere(int cx, int cy, double r, int color) {
    const int NP = 12, NT = 24;
    setcolor(color);

    // Circles of constant phi (latitude).
    for (int i = 0; i <= NP; i++) {
        double phi = PI * i / NP;
        int px = 0, py = 0;
        for (int j = 0; j <= NT; j++) {
            double th = 2 * PI * j / NT;
            double x = r * sin(phi) * cos(th);
            double y = r * sin(phi) * sin(th);
            double z = r * cos(phi);
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    // Meridians (constant theta).
    for (int j = 0; j < NT; j++) {
        double th = 2 * PI * j / NT;
        int px = 0, py = 0;
        for (int i = 0; i <= NP; i++) {
            double phi = PI * i / NP;
            double x = r * sin(phi) * cos(th);
            double y = r * sin(phi) * sin(th);
            double z = r * cos(phi);
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

void drawEllipsoid(int cx, int cy, double a, double b, double c, int color) {
    const int NP = 12, NT = 24;
    setcolor(color);

    for (int i = 0; i <= NP; i++) {
        double phi = PI * i / NP;
        int px = 0, py = 0;
        for (int j = 0; j <= NT; j++) {
            double th = 2 * PI * j / NT;
            double x = a * sin(phi) * cos(th);
            double y = b * sin(phi) * sin(th);
            double z = c * cos(phi);
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    for (int j = 0; j < NT; j++) {
        double th = 2 * PI * j / NT;
        int px = 0, py = 0;
        for (int i = 0; i <= NP; i++) {
            double phi = PI * i / NP;
            double x = a * sin(phi) * cos(th);
            double y = b * sin(phi) * sin(th);
            double z = c * cos(phi);
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

void drawParaboloid(int cx, int cy, double a, double b, double h, int color) {
    const int NU = 12, NT = 24;
    setcolor(color);

    // Rings of constant radial parameter phi.
    for (int i = 0; i <= NU; i++) {
        double phi = (double)i / NU;
        int px = 0, py = 0;
        for (int j = 0; j <= NT; j++) {
            double th = 2 * PI * j / NT;
            double x = a * phi * cos(th);
            double y = b * phi * sin(th);
            double z = h * phi * phi;
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    // Radial lines of constant theta.
    for (int j = 0; j < NT; j++) {
        double th = 2 * PI * j / NT;
        int px = 0, py = 0;
        for (int i = 0; i <= NU; i++) {
            double phi = (double)i / NU;
            double x = a * phi * cos(th);
            double y = b * phi * sin(th);
            double z = h * phi * phi;
            int sx, sy;
            project(x, y, z, cx, cy, sx, sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

int main() {
    double r  = ask("Sphere radius r", 70);
    double a  = ask("Ellipsoid semi-axis a", 80);
    double b  = ask("Ellipsoid semi-axis b", 55);
    double c  = ask("Ellipsoid semi-axis c", 65);
    double pa = ask("Paraboloid coefficient a", 70);
    double pb = ask("Paraboloid coefficient b", 70);
    double ph = ask("Paraboloid height h", 80);

    printf("\nSphere     : r = %g\n", r);
    printf("Ellipsoid  : a = %g, b = %g, c = %g\n", a, b, c);
    printf("Paraboloid : a = %g, b = %g, h = %g\n", pa, pb, ph);

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    drawSphere(110, 230, r, CYAN);
    drawEllipsoid(320, 230, a, b, c, GREEN);
    drawParaboloid(530, 300, pa, pb, ph, YELLOW);

    setcolor(WHITE);
    outtextxy(10, 8, "Parametric wireframes (orthographic isometric projection)");
    setcolor(CYAN);   outtextxy(60, 70, "Sphere");
    setcolor(GREEN);  outtextxy(280, 70, "Ellipsoid");
    setcolor(YELLOW); outtextxy(470, 70, "Paraboloid");
    setcolor(WHITE);
    outtextxy(80, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
