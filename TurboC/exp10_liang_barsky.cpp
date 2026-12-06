/* Exp 10 - Liang-Barsky parametric line clipping.  Prints the p and q
 *          values and compares the computation count with Cohen-Sutherland.
 *
 * Turbo C++ 3.00 version.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define INSIDE 0
#define LEFT   1
#define RIGHT  2
#define BOTTOM 4
#define TOP    8

int xmin = 140, ymin = 100, xmax = 500, ymax = 380;
int lbTests = 0, lbDivs = 0;
int csIters = 0, csDivs = 0;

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

static int askInt(const char *label, int def) {
    return (int)ask(label, (double)def);
}

static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

int clipTest(double p, double q, double *u1, double *u2) {
    double r;
    lbTests++;
    if (fabs(p) < 1e-9) return (q >= 0);
    r = q / p;
    lbDivs++;
    if (p < 0) {
        if (r > *u2) return 0;
        if (r > *u1) *u1 = r;
    } else {
        if (r < *u1) return 0;
        if (r < *u2) *u2 = r;
    }
    return 1;
}

int liangBarsky(double x1, double y1, double x2, double y2,
                double *ax, double *ay, double *bx, double *by) {
    double dx, dy, u1, u2;
    double p[4], q[4];
    int i, ok;
    const char *edge[4];

    dx = x2 - x1;
    dy = y2 - y1;
    u1 = 0;
    u2 = 1;

    p[0] = -dx;        q[0] = x1 - xmin;
    p[1] =  dx;        q[1] = xmax - x1;
    p[2] = -dy;        q[2] = y1 - ymin;
    p[3] =  dy;        q[3] = ymax - y1;
    edge[0] = "left"; edge[1] = "right";
    edge[2] = "bottom"; edge[3] = "top";

    printf("    edge       p          q\n");
    for (i = 0; i < 4; i++)
        printf("    %-7s %9.2f  %9.2f\n", edge[i], p[i], q[i]);

    ok = clipTest(p[0], q[0], &u1, &u2) &&
         clipTest(p[1], q[1], &u1, &u2) &&
         clipTest(p[2], q[2], &u1, &u2) &&
         clipTest(p[3], q[3], &u1, &u2);

    printf("    u1 = %.4f   u2 = %.4f   -> %s\n",
           u1, u2, ok ? "accepted" : "rejected");
    if (!ok || u1 > u2) return 0;

    *ax = x1 + u1 * dx; *ay = y1 + u1 * dy;
    *bx = x1 + u2 * dx; *by = y1 + u2 * dy;
    return 1;
}

int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin)      code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin)      code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

int cohenSutherland(double *x1, double *y1, double *x2, double *y2) {
    int c1, c2, c;
    double x, y;

    c1 = outcode(*x1, *y1);
    c2 = outcode(*x2, *y2);

    for (;;) {
        if ((c1 | c2) == 0) return 1;
        if ((c1 & c2) != 0) return 0;

        c = c1 ? c1 : c2;
        x = 0; y = 0;
        csIters++;
        csDivs++;

        if (c & TOP) {
            y = ymin;
            x = *x1 + (*x2 - *x1) * (ymin - *y1) / (*y2 - *y1);
        } else if (c & BOTTOM) {
            y = ymax;
            x = *x1 + (*x2 - *x1) * (ymax - *y1) / (*y2 - *y1);
        } else if (c & RIGHT) {
            x = xmax;
            y = *y1 + (*y2 - *y1) * (xmax - *x1) / (*x2 - *x1);
        } else {
            x = xmin;
            y = *y1 + (*y2 - *y1) * (xmin - *x1) / (*x2 - *x1);
        }

        if (c == c1) {
            *x1 = x; *y1 = y; c1 = outcode(*x1, *y1);
        } else {
            *x2 = x; *y2 = y; c2 = outcode(*x2, *y2);
        }
    }
}

int main() {
    double lines[20][4];
    double x1, y1, x2, y2, ax, ay, bx, by;
    int i, n, keep, gd, gm;


    printf("Clipping window (xmin ymin xmax ymax).  Enter keeps the default.\n");
    xmin = askInt("xmin", xmin);
    ymin = askInt("ymin", ymin);
    xmax = askInt("xmax", xmax);
    ymax = askInt("ymax", ymax);

    lines[0][0] = 60;  lines[0][1] = 60;  lines[0][2] = 580; lines[0][3] = 440;
    lines[1][0] = 60;  lines[1][1] = 200; lines[1][2] = 580; lines[1][3] = 200;
    lines[2][0] = 300; lines[2][1] = 40;  lines[2][2] = 300; lines[2][3] = 440;
    lines[3][0] = 180; lines[3][1] = 150; lines[3][2] = 450; lines[3][3] = 330;
    lines[4][0] = 40;  lines[4][1] = 40;  lines[4][2] = 90;  lines[4][3] = 80;

    n = askInt("Number of lines", 5);
    if (n < 0) n = 0;
    if (n > 20) n = 20;
    for (i = 0; i < n; i++) {
        if (i >= 5) {
            lines[i][0] = 60; lines[i][1] = 60;
            lines[i][2] = 580; lines[i][3] = 440;
        }
        printf("Line %d\n", i + 1);
        lines[i][0] = ask("  x1", lines[i][0]);
        lines[i][1] = ask("  y1", lines[i][1]);
        lines[i][2] = ask("  x2", lines[i][2]);
        lines[i][3] = ask("  y2", lines[i][3]);
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    setcolor(LIGHTGRAY);
    for (i = 0; i < n; i++)
        line(roundI(lines[i][0]), roundI(lines[i][1]),
             roundI(lines[i][2]), roundI(lines[i][3]));

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(YELLOW);

    printf("\n  ===== Liang-Barsky =====\n");
    for (i = 0; i < n; i++) {
        x1 = lines[i][0]; y1 = lines[i][1];
        x2 = lines[i][2]; y2 = lines[i][3];
        ax = 0; ay = 0; bx = 0; by = 0;

        printf("  line %d: (%.1f,%.1f)-(%.1f,%.1f)\n", i + 1, x1, y1, x2, y2);
        if (liangBarsky(x1, y1, x2, y2, &ax, &ay, &bx, &by)) {
            line(roundI(ax), roundI(ay), roundI(bx), roundI(by));
            printf("    clipped -> (%.1f,%.1f)-(%.1f,%.1f)\n", ax, ay, bx, by);
        }
    }

    printf("\n  ===== Cohen-Sutherland (same lines, count only) =====\n");
    for (i = 0; i < n; i++) {
        ax = lines[i][0]; ay = lines[i][1];
        bx = lines[i][2]; by = lines[i][3];
        keep = cohenSutherland(&ax, &ay, &bx, &by);
        printf("  line %d: %s\n", i + 1, keep ? "accepted/clipped" : "rejected");
    }

    printf("\n  ===== computation comparison =====\n");
    printf("  Liang-Barsky     : %d p/q tests, %d divisions\n", lbTests, lbDivs);
    printf("  Cohen-Sutherland : %d iterations, %d divisions\n", csIters, csDivs);
    printf("  (Liang-Barsky uses a fixed four tests per line; Cohen-Sutherland\n");
    printf("   repeats until both outcodes are zero.)\n");

    setcolor(WHITE);
    text(10, 8, "Liang-Barsky: GRAY original, YELLOW clipped");
    text(10, 26, "p/q values and comparison printed on the console");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
