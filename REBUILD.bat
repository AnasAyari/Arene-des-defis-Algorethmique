@echo off
echo ========================================
echo  building arena with modern ui
echo ========================================
echo.

echo creating data directory...
if not exist data mkdir data

echo cleaning previous build...
mingw32-make clean

echo.
echo building project...
mingw32-make

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo  build successful!
    echo ========================================
    echo.
    echo run arena.exe to see the modern ui!
    echo your scores will be saved in data/
) else (
    echo.
    echo ========================================
    echo  build failed!
    echo ========================================
    echo.
    echo check errors above.
)

pause
