/* Exp 14 - sphere, ellipsoid and paraboloid as parametric wireframes.
 *
 * Sphere     : x = r sin(phi) cos(theta), y = r sin(phi) sin(theta), z = r cos(phi)
 * Ellipsoid  : x = a sin(phi) cos(theta), y = b sin(phi) sin(theta), z = c cos(phi)
 * Paraboloid : x = a phi cos(theta),      y = b phi sin(theta),      z = h phi^2
 *
 * Turbo C++ 3.00 version.  Orthographic isometric projection.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979

static int roundI(double v) {
    return (int)floor(v + 0.5);
}

static double ask(const char *label, double def) {
    char buf[80];
    printf("%s [%g]: ", label, def);
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return def;
    if (buf[0] == '\0' || buf[0] == '\n') return def;
    return atof(buf);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

void project(double x, double y, double z, int cx, int cy, int *sx, int *sy) {
    *sx = cx + roundI((x - y) * 0.8660254);
    *sy = cy + roundI((x + y) * 0.5 - z);
}

void drawSphere(int cx, int cy, double r, int color) {
    int i, j, px, py, sx, sy;
    double phi, th, x, y, z;

    setcolor(color);

    for (i = 0; i <= 12; i++) {
        phi = PI * i / 12.0;
        for (j = 0; j <= 24; j++) {
            th = 2 * PI * j / 24.0;
            x = r * sin(phi) * cos(th);
            y = r * sin(phi) * sin(th);
            z = r * cos(phi);
            project(x, y, z, cx, cy, &sx, &sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    for (j = 0; j < 24; j++) {
        th = 2 * PI * j / 24.0;
        for (i = 0; i <= 12; i++) {
            phi = PI * i / 12.0;
            x = r * sin(phi) * cos(th);
            y = r * sin(phi) * sin(th);
            z = r * cos(phi);
            project(x, y, z, cx, cy, &sx, &sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

void drawEllipsoid(int cx, int cy, double a, double b, double c, int color) {
    int i, j, px, py, sx, sy;
    double phi, th, x, y, z;

    setcolor(color);

    for (i = 0; i <= 12; i++) {
        phi = PI * i / 12.0;
        for (j = 0; j <= 24; j++) {
            th = 2 * PI * j / 24.0;
            x = a * sin(phi) * cos(th);
            y = b * sin(phi) * sin(th);
            z = c * cos(phi);
            project(x, y, z, cx, cy, &sx, &sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    for (j = 0; j < 24; j++) {
        th = 2 * PI * j / 24.0;
        for (i = 0; i <= 12; i++) {
            phi = PI * i / 12.0;
            x = a * sin(phi) * cos(th);
            y = b * sin(phi) * sin(th);
            z = c * cos(phi);
            project(x, y, z, cx, cy, &sx, &sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

void drawParaboloid(int cx, int cy, double a, double b, double h, int color) {
    int i, j, px, py, sx, sy;
    double phi, th, x, y, z;

    setcolor(color);

    for (i = 0; i <= 12; i++) {
        phi = i / 12.0;
        for (j = 0; j <= 24; j++) {
            th = 2 * PI * j / 24.0;
            x = a * phi * cos(th);
            y = b * phi * sin(th);
            z = h * phi * phi;
            project(x, y, z, cx, cy, &sx, &sy);
            if (j > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    for (j = 0; j < 24; j++) {
        th = 2 * PI * j / 24.0;
        for (i = 0; i <= 12; i++) {
            phi = i / 12.0;
            x = a * phi * cos(th);
            y = b * phi * sin(th);
            z = h * phi * phi;
            project(x, y, z, cx, cy, &sx, &sy);
            if (i > 0) line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }
}

int main() {
    double r, a, b, c, pa, pb, ph;
    int gd, gm;

    r  = ask("Sphere radius r", 70);
    a  = ask("Ellipsoid semi-axis a", 80);
    b  = ask("Ellipsoid semi-axis b", 55);
    c  = ask("Ellipsoid semi-axis c", 65);
    pa = ask("Paraboloid coefficient a", 70);
    pb = ask("Paraboloid coefficient b", 70);
    ph = ask("Paraboloid height h", 80);

    printf("\nSphere     : r = %g\n", r);
    printf("Ellipsoid  : a = %g, b = %g, c = %g\n", a, b, c);
    printf("Paraboloid : a = %g, b = %g, h = %g\n", pa, pb, ph);

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    drawSphere(110, 230, r, CYAN);
    drawEllipsoid(320, 230, a, b, c, GREEN);
    drawParaboloid(530, 300, pa, pb, ph, YELLOW);

    setcolor(WHITE);
    text(10, 8, "Parametric wireframes (orthographic isometric projection)");
    setcolor(CYAN);   text(60, 70, "Sphere");
    setcolor(GREEN);  text(280, 70, "Ellipsoid");
    setcolor(YELLOW); text(470, 70, "Paraboloid");
    setcolor(WHITE);  text(80, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
