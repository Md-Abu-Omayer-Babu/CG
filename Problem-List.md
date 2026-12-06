# Jatiya Kabi Kazi Nazrul Islam University
## Department of Computer Science and Engineering

**4th Year, 2nd Semester Final Exam – 2026**

- **Course:** CSE 428 (Computer Graphics Lab)
- **Session:** 2021–22
- **Full Marks:** 60 (Lab report 10 + Viva-voce 20 + Experiment 30)
- **Time:** 6 hours

## Group-I

1. Write a C++ program to draw a line between two points given by the user using (a) the direct line equation `y = mx + c` and (b) the DDA algorithm. Test lines with slopes `m < 1`, `m > 1`, and `m < 0`.
2. Implement Bresenham's line drawing algorithm for all octants using only integer arithmetic. Draw a line between two user-given points and tabulate the decision parameter at each step.
3. Draw a circle for a user-given center and radius using (a) the eight-way symmetric point method, (b) the second-order polynomial method, and (c) the trigonometric method.
4. Implement Bresenham's circle algorithm using the initial decision parameter `d = 3 - 2r`, given a user-provided center and radius. List the points generated for one octant and extend them to the full circle by symmetry.
5. Implement the midpoint circle algorithm with initial decision parameter `p = 1 - r` for a user-given center and radius.
6. For a triangle whose vertices are given by the user, apply, using homogeneous coordinates and matrix multiplication: (a) translation; (b) rotation about the origin and about an arbitrary pivot point; (c) scaling. The translation distances, rotation angle, pivot point, and scaling factors are to be input by the user. Display the original and transformed triangles together.
7. For a user-given point `P(x, y)`, find its new coordinates when the coordinate axes are (a) translated, (b) rotated, and (c) scaled by user-given values. Verify each result by comparing it with the corresponding inverse object transformation.
8. For a rectangle whose corners are given by the user, apply (a) x-shear, (b) y-shear, and (c) a combined XY shear, using user-given shear factors. Display the original and sheared shapes, and write the transformation matrix for each case.

## Group-II

9. Implement the Cohen–Sutherland algorithm for a user-given clipping window `(x_min, y_min, x_max, y_max)`. Assign `4-bit` region codes and clip several user-given lines, classifying each as accepted, rejected, or partially clipped.
10. Implement the Liang–Barsky algorithm using the parametric line equation and the `p` and `q` values. Clip user-given lines against a user-given window, and compare the number of computations with the Cohen–Sutherland algorithm.
11. Clip a user-given polygon against a user-given rectangular window, processing the left, right, bottom, and top edges in turn. Show the vertex list after each stage and draw the final clipped polygon.
12. Implement the Weiler–Atherton algorithm to clip a user-given concave polygon against a rectangular window. Identify the entering and leaving intersection points, and generate the clipped polygon(s), including a case in which the result consists of more than one polygon.
13. Draw a cubic Bézier curve for four user-given control points using Bernstein blending functions. Plot the four blending functions, then move one control point and show its effect on the curve.
14. Generate a sphere, an ellipsoid, and a paraboloid from user-given parameters (radii or coefficients) using parametric equations in the angles `θ` and `φ`. Display each as a wireframe using an orthographic or perspective projection.
15. Implement B-spline basis functions using the Cox–de Boor recursion. For a user-given number of control points and their coordinates, draw a B-spline of user-given order `k` with a uniform knot vector, and compare it with a B-spline of a different order for the same points.
16. Implement the Z-buffer algorithm to render two or more user-given overlapping polygons with different depths and colors. Initialize the depth and frame buffers, compute the depth at each pixel by interpolation, and demonstrate correct hidden-surface removal.
17. Implement the scan-line algorithm for filling a user-given polygon. Build the Edge Table (ET) and the Active Edge Table (AET), and fill the polygon scan line by scan line.
18. Implement Warnock's area-subdivision algorithm for hidden-surface removal on user-given polygons. Recursively divide the screen into four quadrants, classify each polygon as surrounding, intersecting, contained, or disjoint, and render the visible surfaces.

## Instructions for Answer Script

- Experiment No.
- Experiment name
- Objectives
- Algorithms
- Result and Discussion
