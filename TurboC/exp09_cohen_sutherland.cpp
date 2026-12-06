/* Exp 09 - Cohen-Sutherland line clipping with 4-bit region codes.
 *          Classifies every line as accepted, rejected or partially clipped.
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

void bin4(int c, char b[]) {
    int i;
    for (i = 0; i < 4; i++)
        b[i] = (c & (1 << (3 - i))) ? '1' : '0';
    b[4] = '\0';
}

int outcode(double x, double y) {
    int code = INSIDE;
    if (x < xmin)      code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin)      code |= TOP;
    else if (y > ymax) code |= BOTTOM;
    return code;
}

int clipSegment(double *x1, double *y1, double *x2, double *y2,
                int *c1, int *c2) {
    double x, y;
    int c;

    for (;;) {
        if ((*c1 | *c2) == 0) return 1;
        if ((*c1 & *c2) != 0) return 0;

        c = *c1 ? *c1 : *c2;
        x = 0; y = 0;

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

        if (c == *c1) {
            *x1 = x; *y1 = y; *c1 = outcode(*x1, *y1);
        } else {
            *x2 = x; *y2 = y; *c2 = outcode(*x2, *y2);
        }
    }
}

int main() {
    double lines[20][4];
    double x1, y1, x2, y2, ax, ay, bx, by;
    int c1, c2, ca, cb, keep, i, n, gd, gm;
    const char *kind;
    char b1[5], b2[5];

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

    printf("\n  Cohen-Sutherland classification\n");
    printf("  bits: LEFT=1 RIGHT=2 BOTTOM=4 TOP=8\n");
    printf("  ------------------------------------------------------------------\n");

    setcolor(YELLOW);
    for (i = 0; i < n; i++) {
        x1 = lines[i][0]; y1 = lines[i][1];
        x2 = lines[i][2]; y2 = lines[i][3];
        c1 = outcode(x1, y1);
        c2 = outcode(x2, y2);

        if ((c1 | c2) == 0)      kind = "ACCEPTED";
        else if ((c1 & c2) != 0) kind = "REJECTED";
        else                     kind = "PARTIALLY CLIPPED";

        ax = x1; ay = y1; bx = x2; by = y2;
        ca = c1; cb = c2;
        keep = clipSegment(&ax, &ay, &bx, &by, &ca, &cb);

        bin4(c1, b1);
        bin4(c2, b2);
        printf("  line %2d: (%6.1f,%6.1f)-(%6.1f,%6.1f)  c1=%s c2=%s  %s\n",
               i + 1, x1, y1, x2, y2, b1, b2, kind);

        if (keep) {
            line(roundI(ax), roundI(ay), roundI(bx), roundI(by));
            printf("            clipped -> (%6.1f,%6.1f)-(%6.1f,%6.1f)\n",
                   ax, ay, bx, by);
        } else {
            printf("            no visible part after clipping\n");
        }
    }

    setcolor(WHITE);
    text(10, 8, "Cohen-Sutherland: GRAY original, YELLOW clipped");
    text(10, 26, "Classification printed on the console");
    text(10, 452, "Press any key...");

    getch();
    closegraph();
    return 0;
}
