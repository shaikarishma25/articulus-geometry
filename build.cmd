@echo off
setlocal
cd /d "%~dp0"
if exist "node_modules\@ryoppippi\zig-win32-x64\zig.exe" set "PATH=%CD%\node_modules\@ryoppippi\zig-win32-x64;%PATH%"
zig version || (echo Install Zig 0.13.0 or run npm.cmd ci --ignore-scripts & exit /b 1)
if not exist bin mkdir bin
if not exist build mkdir build
copy /y Assignment\glut32.dll bin\glut32.dll >nul || exit /b 1
set "FLAGS=c++ -target x86-windows-gnu -std=c++11 -O2 -s -fno-exceptions -fno-rtti -DGLUT_DISABLE_ATEXIT_HACK"
set "SRC=Assignment\main.cpp Assignment\Canvas.cpp Assignment\MyCanvas.cpp"
set "LIBS=Assignment\glut32.lib -lopengl32 -lglu32 -luser32 -lgdi32"
zig %FLAGS% %SRC% %LIBS% -o bin\Raster.exe || exit /b 1
zig %FLAGS% -DFITTING %SRC% %LIBS% -o bin\Fit.exe || exit /b 1
if /i not "%~1"=="test" exit /b 0
zig %FLAGS% Assignment\Tests.cpp -o build\GeometryTests.exe || exit /b 1
build\GeometryTests.exe || exit /b 1
bin\Raster.exe --test || exit /b 1
bin\Fit.exe --test || exit /b 1
echo All tests passed.

