# Computer Graphics Lab — C++ with `graphics.h`

18 short, standalone lab programs, ready for the exam. One file per experiment,
one clear demo per file, same skeleton everywhere — only the algorithm changes.

```
Linux/     tested version for this machine (VS Code + X11 graphics.h shim)
Windows/   identical .cpp files for Code::Blocks / Dev-C++ with WinBGIm
screenshots/  expected output of every program
CHEATSHEET.md  formulas + viva questions (read this before the exam)
```

## Quick start — Linux

Dependencies (already present on this machine):

```bash
sudo apt install g++ libx11-dev
```

Then:

```bash
cd Linux
make                # build all 18 programs into Linux/build/
make run05          # build and run experiment 05
```

Single program without `make`:

```bash
mkdir -p build
g++ -std=c++17 -O2 exp01_line_direct_dda.cpp -Iinclude -lX11 -o build/exp01
./build/exp01
```

**VS Code:** open the project folder (or the `Linux` folder), open any `.cpp`,
press `Ctrl+Shift+B` to build and run the current file. The included
`Linux/include/graphics.h` is a small X11 implementation of the Turbo-C /
WinBGIm API, so no libgraph installation is needed. The experiment sources use
only standard `graphics.h` calls; if your own VS Code extension already provides
a working `graphics.h`, you may compile without `-Iinclude`.

The window is 640×480. Press any key (or close the window) to exit.

## Quick start — Windows (Code::Blocks + WinBGIm)

1. Install Code::Blocks with MinGW.
2. Install WinBGIm: copy `graphics.h` and `winbgim.h` into the MinGW
   `include` folder, and `libbgi.a` into the MinGW `lib` folder.
3. In *Project → Build options → Linker settings* add:

```
-lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

4. Open any `.cpp` from `Windows/`, or double-click `build_all.bat` to compile
   every program into `Windows/build/`.

The sources are byte-identical to the Linux ones. `initgraph(&gd, &gm, "")`
works with WinBGIm; Turbo C++ users would use their BGI path instead.

## Experiments

| # | File | What it draws |
|---|------|----------------|
| 01 | `exp01_line_direct_dda.cpp` | line by `y = mx + c` and by DDA |
| 02 | `exp02_bresenham_line.cpp` | one general all-octant Bresenham line routine |
| 03 | `exp03_circle_poly_trig.cpp` | circle by symmetry + polynomial, and by trigonometry |
| 04 | `exp04_bresenham_circle.cpp` | Bresenham circle, `p = 3 - 2r` |
| 05 | `exp05_midpoint_circle.cpp` | midpoint circle, `p = 1 - r` |
| 06 | `exp06_geometric_transform.cpp` | object translation, rotation, scaling |
| 07 | `exp07_coordinate_transform.cpp` | the same three as coordinate-axis changes |
| 08 | `exp08_shearing.cpp` | X-shear, Y-shear, combined shear |
| 09 | `exp09_cohen_sutherland.cpp` | Cohen–Sutherland line clipping |
| 10 | `exp10_liang_barsky.cpp` | Liang–Barsky parametric line clipping |
| 11 | `exp11_weiler_atherton.cpp` | Weiler–Atherton polygon clipping |
| 12 | `exp12_sutherland_hodgman.cpp` | Sutherland–Hodgman polygon clipping |
| 13 | `exp13_bezier_blending.cpp` | cubic Bezier curve from Bernstein blending |
| 14 | `exp14_quadratic_surface.cpp` | hyperbolic paraboloid wireframe |
| 15 | `exp15_bspline.cpp` | uniform cubic B-spline curve |
| 16 | `exp16_z_buffer.cpp` | two intersecting triangles with a depth buffer |
| 17 | `exp17_scanline_fill.cpp` | scan-line polygon fill |
| 18 | `exp18_midpoint_subdivision.cpp` | midpoint-subdivision line clipping |

Each file starts with a short comment giving the formula/algorithm, so the code
is self-explanatory during a viva.

## Expected output

`screenshots/` contains one PNG per experiment. `contact_sheet.png` shows all
18 outputs at a glance:

![all experiments](screenshots/contact_sheet.png)

## Testing helpers (Linux shim only)

```bash
GRAPHICS_AUTOCLOSE=500 ./build/exp09_cohen_sutherland   # auto-close after 500 ms
GRAPHICS_DUMP=out.bmp ./build/exp09_cohen_sutherland    # save a BMP screenshot
```

These environment variables are ignored by the Windows build.

## Finally

Read **CHEATSHEET.md**. It has the boilerplate, every formula in one place,
the 3×3 matrices, common mistakes, and the usual viva questions.
# CG
