@echo off
setlocal
if not exist build mkdir build

set LIBS=-lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

for %%f in (exp*.cpp) do (
    echo Building %%f ...
    g++ -std=c++17 "%%f" -o "build\%%~nf.exe" %LIBS%
    if errorlevel 1 goto :err
)

echo.
echo All programs built in the "build" folder.
pause
exit /b 0

:err
echo.
echo Build failed. Check that WinBGIm and MinGW are installed (see README.md).
pause
exit /b 1
