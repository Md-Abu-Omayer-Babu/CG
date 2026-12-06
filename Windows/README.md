# Windows build — Code::Blocks / Dev-C++ with WinBGIm

The `.cpp` files here are identical to `../Linux/`. Only the graphics library
(`graphics.h` + `libbgi.a`) is different.

## 1. Install WinBGIm

1. Install **Code::Blocks with MinGW** (or Dev-C++ with MinGW).
2. Get the WinBGIm package (`graphics.h`, `winbgim.h`, `libbgi.a`).
3. Copy `graphics.h` and `winbgim.h` into the MinGW `include` folder.
4. Copy `libbgi.a` into the MinGW `lib` folder.

Typical locations:

```
C:\Program Files\CodeBlocks\MinGW\include\
C:\Program Files\CodeBlocks\MinGW\lib\
```

## 2. Linker settings

In *Project → Build options → Linker settings*, add these libraries (in this
order):

```
-lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

If you compile from a terminal / MSYS2 MinGW instead:

```bat
g++ -std=c++17 exp09_cohen_sutherland.cpp -o build\exp09.exe ^
    -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

## 3. Build everything

Double-click **`build_all.bat`**. It compiles every `exp*.cpp` into `build\`.

## 4. Run

Open a program in Code::Blocks and press **F9** (build and run), or run the
`.exe` from `build\`.

Every program first asks for the user-given values; press **Enter** to accept
the built-in demo value. It then waits for a key press at the end (`getch()`),
so the window stays open until you press a key or close it.

## Notes

* `initgraph(&gd, &gm, "")` works with WinBGIm.
* If your WinBGIm version declares `outtextxy` with a non-const `char*`, the
  string-literal calls may produce a warning; they still compile with MinGW.
* The Linux-only `GRAPHICS_DUMP` / `GRAPHICS_AUTOCLOSE` environment variables
  are not used by this build.
* If Code::Blocks cannot find `graphics.h`, add the MinGW `include` directory
  to *Project → Build options → Search directories → Compiler*.
