@echo off
REM build script for windows using mingw

REM check if gcc is available
where gcc >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: GCC not found. Please install MinGW or MinGW-w64.
    echo Download from: https://www.mingw-w64.org/
    pause
    exit /b 1
)

echo building arena de defis algorithmiques...
echo.

REM create directories
if not exist "build" mkdir build
if not exist "data" mkdir data

REM compile source files
echo compiling main sources...
gcc -Wall -Wextra -O2 -c src/main.c -o build/main.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c src/common.c -o build/common.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c src/ui.c -o build/ui.o -I./include
if %errorlevel% neq 0 goto error

echo compiling challenge modules...
gcc -Wall -Wextra -O2 -c challenges/compte_bon.c -o build/compte_bon.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c challenges/mastermind.c -o build/mastermind.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c challenges/robot.c -o build/robot.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c challenges/sorting.c -o build/sorting.o -I./include
if %errorlevel% neq 0 goto error

gcc -Wall -Wextra -O2 -c challenges/maze.c -o build/maze.o -I./include
if %errorlevel% neq 0 goto error

echo linking executable...
gcc build/main.o build/common.o build/ui.o build/compte_bon.o build/mastermind.o build/robot.o build/sorting.o build/maze.o -o Arena.exe -lgdi32 -luser32 -lkernel32 -mwindows
if %errorlevel% neq 0 goto error

echo.
echo Build successful! Executable: Arena.exe
echo.
echo To run: Arena.exe
pause
exit /b 0

:error
echo.
echo Build failed!
pause
exit /b 1
