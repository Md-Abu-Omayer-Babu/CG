# Computer Graphics Lab — C++ with `graphics.h`

18 short, standalone lab programs, ready for the exam. One file per experiment,
one clear demo per file, same skeleton everywhere — only the algorithm changes.

Every program asks for the values that the question paper calls "user-given".
Press **Enter** to accept the built-in demo value.  If input is redirected or
unavailable (for example when taking an automatic screenshot), the defaults are
used automatically, so the programs still run unattended.

```
Linux/     tested version for this machine (VS Code + X11 graphics.h shim)
Windows/   identical .cpp files for Code::Blocks / Dev-C++ with WinBGIm
TurboC/    Turbo C++ 3.00 versions (no STL, fixed-size arrays)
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

## Quick start — Turbo C++ 3.00

The `TurboC/` folder contains one `.cpp` per experiment for the 16-bit Turbo
C++ 3.00 compiler.  It uses **no STL and no modern headers** (`<cmath>`,
`<iostream>`, `<vector>`, etc. do not exist there).  Open a file in the Turbo
C++ IDE and check the BGI path in `initgraph`:

```c
initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");
```

See `TurboC/README.md` for details and memory notes (Experiment 16 uses a
reduced-size depth buffer to fit the 16-bit data segment).

## Experiments

| # | File | What it draws |
|---|------|----------------|
| 01 | `exp01_line_direct_dda.cpp` | line by `y = mx + c` and by DDA, testing `m < 1`, `m > 1`, `m < 0` |
| 02 | `exp02_bresenham_line.cpp` | all-octant Bresenham line + decision-parameter table |
| 03 | `exp03_circle_poly_trig.cpp` | circle by 8-way symmetry, second-order polynomial, trigonometry |
| 04 | `exp04_bresenham_circle.cpp` | Bresenham circle `d = 3 - 2r` + one-octant point table |
| 05 | `exp05_midpoint_circle.cpp` | midpoint circle `p = 1 - r` |
| 06 | `exp06_geometric_transform.cpp` | homogeneous translation, rotation about origin/pivot, scaling |
| 07 | `exp07_coordinate_transform.cpp` | axis translation/rotation/scaling + inverse verification |
| 08 | `exp08_shearing.cpp` | x-shear, y-shear, combined xy-shear with matrices |
| 09 | `exp09_cohen_sutherland.cpp` | Cohen–Sutherland clipping with accepted/rejected/partial classification |
| 10 | `exp10_liang_barsky.cpp` | Liang–Barsky `p,q` clipping + computation comparison |
| 11 | `exp11_sutherland_hodgman.cpp` | Sutherland–Hodgman clipping with vertex list after each stage |
| 12 | `exp12_weiler_atherton.cpp` | Weiler–Atherton clipping of a concave polygon into multiple pieces |
| 13 | `exp13_bezier_blending.cpp` | cubic Bezier, the four blending functions, moved control point |
| 14 | `exp14_parametric_surfaces.cpp` | sphere, ellipsoid and paraboloid wireframes |
| 15 | `exp15_bspline.cpp` | Cox–de Boor B-spline of arbitrary order, two orders compared |
| 16 | `exp16_z_buffer.cpp` | three overlapping triangles with a depth buffer |
| 17 | `exp17_scanline_fill.cpp` | scan-line fill using an Edge Table and Active Edge Table |
| 18 | `exp18_warnock.cpp` | Warnock area-subdivision hidden-surface removal |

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
