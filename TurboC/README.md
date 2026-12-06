# Turbo C++ 3.00 versions

Turbo C++ 3.00 is a **pre-standard, 16-bit compiler**.  It does not have
`<cmath>`, `<cstdio>`, `<iostream>`, `<algorithm>`, `<vector>`, `<string>`,
`std::`, `bool`, `nullptr`, `lround` or `snprintf`.  The modern versions in
`../Linux/` and `../Windows/` therefore cannot compile there.

This folder contains one `.cpp` per experiment written for Turbo C++ 3.00:

* headers used: `<graphics.h>`, `<conio.h>`, `<stdio.h>`, `<stdlib.h>`,
  `<math.h>`
* fixed-size arrays instead of STL containers
* `printf`/`fgets`/`atof` instead of iostreams
* `int` instead of `bool`
* `floor(x + 0.5)` instead of `lround`
* `sprintf` instead of `snprintf`

## Compile and run in the Turbo C++ 3.00 IDE

1. Open the required `.cpp` file (for example `exp01_line_direct_dda.cpp`).
2. Check the BGI path in `initgraph`:

   ```c
   initgraph(&gd, &gm, (char *)"C:\\TC\\BGI");
   ```

   Change it to your BGI folder if necessary (`C:\TURBOC3\BGI`, etc.).
3. Choose **Compile → Compile** (or `Alt+F9`), then **Run** (`Ctrl+F9`).
4. At the prompts, press **Enter** to keep the built-in demo value.

If you compile from the command line rather than the IDE and the linker
reports missing math symbols, add `MATH.LIB` to the project/link line.

## Notes

* **Experiment 16 (Z-buffer)** uses a 128×96 depth buffer because a full
  640×480 `float` buffer is too large for the 16-bit data segment.  Each
  depth cell covers a 5×5 block of the screen, and the BGI screen is the
  frame buffer.  If memory allows, change `ZW`/`ZH`/`BS` at the top of
  `exp16_z_buffer.cpp` to `160`/`120`/`4` for a sharper picture.
* Tables and classifications are printed with `printf` while the graphics
  screen is active.  Press a key at the end; `closegraph()` returns to the
  text screen where the full output is visible.
* All 18 files were syntax-checked with a C++98 compiler and run against a
  compatible graphics shim to verify the drawing logic.
