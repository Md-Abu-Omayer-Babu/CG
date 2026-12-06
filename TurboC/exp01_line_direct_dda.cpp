/* Exp 01 - line by the direct equation y = mx + c and by DDA
 *
 * Turbo C++ 3.00 version.  Uses only <graphics.h>, <conio.h>, <stdio.h>,
 * <stdlib.h> and <math.h>.  No STL, no <cmath>, no <iostream>.
 *
 * The direct method loops over x when |m| <= 1 and over y when |m| > 1.
 * Three slopes are tested: m < 1, m > 1 and m < 0.
 */
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

static int roundI(double v) {
    return (int)floor(v + 0.5);
}

/* Read one line.  An empty line keeps the default. */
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

/* Turbo C++ 3.00 BGI expects char far *, so cast away const. */
static void text(int x, int y, const char *s) {
    outtextxy(x, y, (char *)s);
}

void directLine(int x1, int y1, int x2, int y2, int color) {
    int y, x;
    double m, c;

    if (x1 == x2) {                              /* vertical */
        for (y = MIN(y1, y2); y <= MAX(y1, y2); y++)
            putpixel(x1, y, color);
        return;
    }

    m = (double)(y2 - y1) / (x2 - x1);
    c = y1 - m * x1;

    if (fabs(m) <= 1.0) {
        for (x = MIN(x1, x2); x <= MAX(x1, x2); x++)
            putpixel(x, roundI(m * x + c), color);
    } else {
        for (y = MIN(y1, y2); y <= MAX(y1, y2); y++)
            putpixel(roundI((y - c) / m), y, color);
    }
}

void ddaLine(int x1, int y1, int x2, int y2, int color) {
    int dx, dy, steps, i;
    double x, y, xInc, yInc;

    dx = x2 - x1;
    dy = y2 - y1;
    steps = MAX(abs(dx), abs(dy));
    if (steps == 0) {
        putpixel(x1, y1, color);
        return;
    }

    x = x1;
    y = y1;
    xInc = (double)dx / steps;
    yInc = (double)dy / steps;

    for (i = 0; i <= steps; i++) {
        putpixel(roundI(x), roundI(y), color);
        x += xInc;
        y += yInc;
    }
}

struct Line {
    int x1, y1, x2, y2;
    const char *name;
};

int main() {
    struct Line demo[3];
    int i, gd, gm;
    double m;

    demo[0].x1 = 60;  demo[0].y1 = 120; demo[0].x2 = 580; demo[0].y2 = 380;
    demo[0].name = "m = 0.5  (|m| < 1)";
    demo[1].x1 = 80;  demo[1].y1 = 60;  demo[1].x2 = 220; demo[1].y2 = 440;
    demo[1].name = "m = 2.71 (|m| > 1)";
    demo[2].x1 = 60;  demo[2].y1 = 420; demo[2].x2 = 580; demo[2].y2 = 120;
    demo[2].name = "m = -0.58 (m < 0)";

    for (i = 0; i < 3; i++) {
        printf("Line %d: %s\n", i + 1, demo[i].name);
        demo[i].x1 = askInt("  x1", demo[i].x1);
        demo[i].y1 = askInt("  y1", demo[i].y1);
        demo[i].x2 = askInt("  x2", demo[i].x2);
        demo[i].y2 = askInt("  y2", demo[i].y2);
    }

    gd = DETECT;
    initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");

    for (i = 0; i < 3; i++) {
        directLine(demo[i].x1, demo[i].y1, demo[i].x2, demo[i].y2, YELLOW);
        ddaLine(demo[i].x1, demo[i].y1 + 5,
                demo[i].x2, demo[i].y2 + 5, CYAN);

        if (demo[i].x2 == demo[i].x1) {
            printf("%-26s (%d,%d) -> (%d,%d)  vertical\n",
                   demo[i].name, demo[i].x1, demo[i].y1,
                   demo[i].x2, demo[i].y2);
        } else {
            m = (double)(demo[i].y2 - demo[i].y1) /
                (demo[i].x2 - demo[i].x1);
            printf("%-26s (%d,%d) -> (%d,%d)  m = %.3f\n",
                   demo[i].name, demo[i].x1, demo[i].y1,
                   demo[i].x2, demo[i].y2, m);
        }
    }

    setcolor(YELLOW);
    text(20, 10, "Direct: y = mx + c");
    setcolor(CYAN);
    text(20, 28, "DDA (offset 5 px)");
    setcolor(WHITE);
    text(20, 450, "3 slopes: m<1, m>1, m<0   Press any key...");

    getch();
    closegraph();
    return 0;
}
