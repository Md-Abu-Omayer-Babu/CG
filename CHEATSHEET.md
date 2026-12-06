# Computer Graphics Lab — Exam Cheat Sheet

Everything you need to reproduce the 18 programs without memorising 18 files.

---

## 1. Boilerplate (write this first, always)

```cpp
#include <graphics.h>
#include <conio.h>
#include <math.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");      // Linux shim / WinBGIm: "" is fine

    // ... drawing ...

    getch();
    closegraph();
    return 0;
}
```

* Screen: `640 × 480`, origin top-left, **y increases downward**.
* `putpixel(x, y, color)`, `line(x1,y1,x2,y2)`, `circle(cx,cy,r)`,
  `rectangle(l,t,r,b)`, `outtextxy(x,y,"text")`.
* Colors used: `WHITE YELLOW CYAN GREEN RED BLUE LIGHTRED DARKGRAY`.
* Compile (Linux): `g++ -std=c++17 prog.cpp -Iinclude -lX11 -o prog`

---

## 2. Core of every experiment

### 01 — Direct line + DDA
```
m = dy/dx;  c = y1 - m*x1
if |m| <= 1:  for x = min..max: y = round(m*x + c)
else:         for y = min..max: x = round((y - c)/m)     (steep line)
DDA: steps = max(|dx|, |dy|);  x += dx/steps;  y += dy/steps
```
Test three lines: `0 < m < 1`, `m > 1`, and `m < 0`.  The direct method must
loop over **y** for a steep line, otherwise it leaves gaps.

### 02 — Bresenham line (all octants)
```
dx=|x2-x1|, dy=|y2-y1|, sx=sign(x2-x1), sy=sign(y2-y1)
err = dx - dy
loop: plot(x,y); e2 = 2*err
      if (e2 > -dy) { err -= dy; x += sx; }
      if (e2 <  dx) { err += dx; y += sy; }
```
Print `step, x, y, err, 2*err` at every step: `err` is the decision parameter.

### 03 — Circle, symmetry / polynomial / trig
```
Circle: x^2 + y^2 = r^2  =>  y = sqrt(r^2 - x^2)
8 symmetric points: (x,y),(-x,y),(x,-y),(-x,-y),(y,x),(-y,x),(y,-x),(-y,-x)
Trig: x = r*cos(t), y = r*sin(t)
```

### 04 — Bresenham circle
```
x=0, y=r, p=3-2r
while (x <= y):
    plot8(x,y)
    if (p < 0) p += 4x + 6
    else     { p += 4(x-y) + 10; y--; }
    x++
```
Print `(x, y, p)` for the first octant before updating `p`.

### 05 — Midpoint circle
```
x=0, y=r, p=1-r
while (x <= y):
    plot8(x,y)
    if (p < 0) p += 2x + 3
    else     { p += 2(x-y) + 5; y--; }
    x++
```

### 06 — Geometric transformations (object moves)
```
Translation: x' = x + tx        y' = y + ty
Rotation:    x' = x cosA - y sinA
             y' = x sinA + y cosA
Scaling:     x' = sx*x          y' = sy*y
Rotation about pivot P: T(P) * R(A) * T(-P)
```
Use a 3x3 homogeneous matrix and multiply the matrices.

### 07 — Coordinate transformations (axes move = inverse)
```
Axes translated by (tx,ty):  x' = x - tx ,  y' = y - ty
Axes rotated by A:           x' =  x cosA + y sinA
                             y' = -x sinA + y cosA
Axes scaled by (sx,sy):      x' = x/sx ,    y' = y/sy
```
Object appears to move **opposite** to the axes.  Verify each result by
applying the corresponding object transformation to the new coordinates; it
must return the original point.

### 08 — Shearing
```
X-shear:  x' = x + shx*y ,  y' = y
Y-shear:  x' = x ,          y' = y + shy*x
Combined: x' = x + shx*y ,  y' = y + shy*x
```

### 09 — Cohen–Sutherland
```
INSIDE=0  LEFT=1  RIGHT=2  BOTTOM=4  TOP=8   (screen: TOP = y < ymin)
accept  if (c1 | c2) == 0
reject  if (c1 & c2) != 0
else clip the endpoint against one set bit and repeat
```
Classify each line as **ACCEPTED**, **REJECTED**, or **PARTIALLY CLIPPED**.

### 10 — Liang–Barsky
```
p[4] = {-dx,  dx, -dy,  dy}
q[4] = {x1-xmin, xmax-x1, y1-ymin, ymax-y1}
u1=0, u2=1
p==0 && q<0  -> reject
p<0 -> u1 = max(u1, q/p)
p>0 -> u2 = min(u2, q/p)
accept if u1 <= u2;  endpoints = P1 + u*dx, P1 + u*dy
```
Print the four `p`, `q` pairs.  Compare the number of tests/divisions with
Cohen–Sutherland on the same lines.

### 11 — Sutherland–Hodgman
For each window edge, for each polygon edge `a -> b`:
```
inside(a)                 -> output a
inside(a) != inside(b)    -> output intersection(a,b)
```
Clip LEFT → RIGHT → BOTTOM → TOP. The output list becomes the next input;
print the vertex list after every stage.

### 12 — Weiler–Atherton
```
1. Insert all subject/window intersections into the subject list,
   marked ENTRY (outside -> inside) or EXIT (inside -> outside).
2. Start at an unvisited ENTRY.
3. Follow the subject forward while inside.
4. At an EXIT, follow the window boundary forward to the next ENTRY
   (same orientation), adding the window corners passed.
5. Repeat until the start is reached, then start again at any unused ENTRY.
```
A concave subject such as a thick arch can produce **more than one** output
polygon; the program prints every ENTRY/EXIT and each resulting polygon.

### 13 — Bezier blending
```
B0=(1-t)^3, B1=3(1-t)^2 t, B2=3(1-t)t^2, B3=t^3
P(t) = B0*P0 + B1*P1 + B2*P2 + B3*P3
```
`t = 0` gives `P0`, `t = 1` gives `P3`; all weights sum to 1.  Plot the four
blending functions, then move one control point and redraw the curve.

### 14 — Parametric surfaces
```
Sphere     : x = r sin(phi) cos(theta), y = r sin(phi) sin(theta), z = r cos(phi)
Ellipsoid  : x = a sin(phi) cos(theta), y = b sin(phi) sin(theta), z = c cos(phi)
Paraboloid : x = a phi cos(theta),      y = b phi sin(theta),      z = h phi^2
Projection : sx = cx + (x-y)*0.866,     sy = cy + (x+y)*0.5 - z
```
Draw lines of constant `theta` and constant `phi` (wireframe).

### 15 — B-spline (Cox–de Boor)
```
N(i,1)(u) = 1 if t[i] <= u < t[i+1], else 0
N(i,k)(u) = (u - t[i]) / (t[i+k-1] - t[i]) * N(i,k-1)(u)
          + (t[i+k] - u) / (t[i+k] - t[i+1]) * N(i+1,k-1)(u)
C(u) = sum N(i,k)(u) * P[i]
```
For `P` control points and order `k`, use `P+k` uniform knots
`t[i] = i`; the domain is `[t[k-1], t[P]]`.  Draw two different orders for
the same control points.

### 16 — Z-buffer
```
Initialise zbuf[] to a very small value and fbuf[] to the background.
For each polygon, for each pixel inside:
  find barycentric weights w0,w1,w2
  z = w0*z0 + w1*z1 + w2*z2
  if (z > zbuf[pixel]) { zbuf[pixel] = z; fbuf[pixel] = colour; }
```
Larger `z` = nearer (viewer on +z side).  Render two or more overlapping
polygons; the order of drawing must not matter.

### 17 — Scan-line fill with ET and AET
```
ET: for every non-horizontal edge (a,b), with a.y < b.y:
    put it in bucket floor(a.y):
        ymax = ceil(b.y), x = x at that y, 1/m = (b.x-a.x)/(b.y-a.y)
for y = ymin .. ymax:
    add ET[y] to the AET
    remove AET edges with ymax <= y
    sort AET by x
    fill pairs (x0,x1), (x2,x3), ...
    x += 1/m for every AET edge
```
Print the ET and a few sample AET states.

### 18 — Warnock area subdivision
```
classify polygon vs window:
    DISJOINT      no overlap
    CONTAINED     all polygon vertices inside the window
    SURROUNDING   the whole window is inside the polygon
    INTERSECTING  a polygon edge crosses the window
if the nearest polygon surrounds the window -> fill the window with it
else if the window is at most 2x2          -> test each pixel, keep nearest
else                                        -> split into four quadrants
```
Recursion stops when the window is empty/disjoint, filled by the nearest
surrounding polygon, or small enough (2x2) for a pixel-level depth test.

---

## 3. Matrices (homogeneous, column vector `[x y 1]ᵀ`)

```
Translation          Rotation (CCW, math)        Scaling
[1  0  tx]           [cos -sin 0]                [sx 0  0]
[0  1  ty]           [sin  cos 0]                [0  sy 0]
[0  0  1 ]           [0    0   1]                [0  0  1]

X-shear              Y-shear                     Combined shear
[1 shx 0]            [1   0 0]                   [1   shx 0]
[0  1  0]            [shy 1 0]                   [shy 1   0]
[0  0  1]            [0   0 1]                   [0   0   1]
```

* Composite: multiply matrices in the order the transformations are applied.
* Coordinate transformation = inverse matrix (`T⁻¹`, `R(-A)`, `S(1/s)`).
* On screen y is down, so a mathematical CCW rotation looks clockwise unless
  you flip y (`sy = 240 - y`) before plotting.

---

## 4. Clipping quick facts

**Cohen–Sutherland region code:** bit set means the point is *outside* that
boundary. `LEFT` = `x < xmin`, `RIGHT` = `x > xmax`, `TOP` = `y < ymin`,
`BOTTOM` = `y > ymax`.

**Liang–Barsky:** `p < 0` means entering the window, `p > 0` means leaving.
The line is rejected when `u1 > u2`.

**Sutherland–Hodgman** works for any subject polygon but the clip window must be
convex. A concave subject can produce extra connecting edges.

**Weiler–Atherton** follows the actual polygon boundary, so it handles concave
polygons and can produce more than one output polygon. The lab version uses a
concave arch that crosses the window twice and prints the two resulting pieces.

---

## 5. Viva questions (with short answers)

1. **Why 8-way symmetry for a circle?**
   A circle is symmetric about both axes and both diagonals; one 45° octant
   determines the other seven points.

2. **DDA vs Bresenham?**
   DDA uses floating-point increments and rounding, so errors accumulate.
   Bresenham uses an integer decision variable, is faster and exact.

3. **Why `p = 3 - 2r` in Bresenham's circle?**
   The initial midpoint test gives `1 - r`. Bresenham uses the equivalent odd
   integer `2(1-r) + 1 = 3 - 2r`, which keeps every update integral (the
   increments become `4x+6` and `4(x-y)+10`).

4. **Why `p = 1 - r` in the midpoint circle?**
   The initial midpoint test at `(1, r-1/2)` gives `1 + (r-1/2)^2 - r^2`,
   which is approximately `1 - r` in integer form.

5. **Trivial accept / trivial reject?**
   Accept when both outcodes are 0. Reject when the bitwise AND of the two
   outcodes is non-zero (both points outside the same boundary).

6. **Why is Liang–Barsky efficient?**
   It solves the clipping in parametric form with four `p,q` tests, avoiding
   repeated endpoint intersection calculations.

7. **Sutherland–Hodgman vs Weiler–Atherton?**
   SH clips edge by edge against a convex window and is simple. WA traverses
   the polygon boundary using entry/exit intersections, handles concave
   polygons, and can output multiple pieces.  The lab program prints the SH
   vertex list after each stage and shows WA producing two pieces from a
   concave arch.

8. **Properties of a Bezier curve?**
   Passes through the first and last control points, lies in the convex hull,
   blending functions are non-negative and sum to 1.

9. **Bezier vs B-spline?**
   Bezier is controlled globally by all points; a B-spline has local control
   (moving one point affects only a few segments) and is smoother.

10. **Why homogeneous coordinates?**
    They let translation be written as a matrix multiplication, so translation,
    rotation and scaling can be combined into one 3×3 matrix.

11. **Z-buffer vs scan-line?**
    Z-buffer stores a depth per pixel, is simple and works for any polygon
    order, but needs memory. Scan-line uses an edge table and active edge list
    and fills one scan line at a time.

12. **Why sort intersections in scan-line fill?**
    The even–odd rule: inside/outside alternates at every crossing, so sorted
    pairs `(x0,x1), (x2,x3), ...` are the interior spans.

13. **Why does polygon clipping need a separate algorithm from line clipping?**
    Clipping each edge independently would lose the connections between edges
    and would not produce a closed polygon.

14. **Geometric vs coordinate transformation?**
    Geometric moves the object in a fixed coordinate system. Coordinate
    transformation keeps the object fixed and changes the axes, so the point
    coordinates change by the inverse transformation.

15. **When does Warnock's recursion stop?**
    When the window is disjoint from every polygon, when the nearest polygon
    surrounds the whole window (fill it at once), or when the window is small
    enough (about 2×2) to test each pixel and keep the nearest surface.

---

## 6. Common mistakes to avoid

* Integer division in a slope: write `(float)dy / dx` or use `double`.
* Vertical/horizontal lines in clipping: handle `p == 0` / equal coordinates
  before dividing.
* Forgetting `x++` in circle loops, or forgetting `y--` on the `p >= 0` branch.
* Using `y = mx + c` when `|m| > 1` (loop over y instead, or use DDA/Bresenham).
* Mixing screen coordinates (y down) with math coordinates (y up).
* Drawing the original and clipped shapes in the same color — use gray for the
  original, white for the window, yellow for the result.
* Forgetting `getch()` before `closegraph()` (the window disappears instantly).
* In Weiler–Atherton, forgetting to keep both polygons in the same orientation.
* In a B-spline of order `k` with `P` control points, using the wrong knot
  count: you need exactly `P + k` uniform knots.
* In Warnock, forgetting the depth comparison, or subdividing forever without
  a 2×2/1×1 stopping rule.

---

## 7. Last-minute exam strategy

Memorise these six cold; the rest are variations:

1. Bresenham line (the `err = dx - dy` version).
2. Bresenham circle (`p = 3 - 2r`).
3. Midpoint circle (`p = 1 - r`).
4. Cohen–Sutherland clipping.
5. Sutherland–Hodgman polygon clipping.
6. Bezier with Bernstein blending.

Then remember:

* Transformations = one 3×3 matrix each; coordinate versions are inverses.
* Liang–Barsky = the four `p,q` tests.
* Z-buffer = interpolate `z`, keep the larger value.
* Scan-line = Edge Table + Active Edge Table, sort by x, fill pairs, `x += 1/m`.
* B-spline = Cox–de Boor recursion; `P` points of order `k` need `P+k` knots.
* Warnock = classify (disjoint/contained/surrounding/intersecting) + quadrant recursion.

If the examiner asks for a "short program", the files here are the expected
size (most are under about 150 lines; Experiments 12 and 18 are longer because
Weiler–Atherton needs extra list handling and Warnock needs recursive
subdivision). Comments are already in each file.
