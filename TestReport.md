# Verification report

## Environment

Windows, 32-bit x86 targets, OpenGL and the GLUT files supplied with the assignment. The tested build uses the Zig 0.13.0 Clang C++ frontend. Visual Studio MSBuild ran Verify.proj, which invokes build.cmd test. The final verification run reported zero warnings and zero errors.

## Results

| Check | Observed result |
| --- | --- |
| Starter integrity | SHA-256 comparison matched the original glut.h, glut32.lib and glut32.dll. |
| Dependency loading | Both test processes detected glut32.dll in their loaded modules. |
| Numerical tests | 31 checks passed. Includes selection tolerance, toggle, small and empty rings, boundary clipping, collinear input, noisy and exact circles, horizontal, vertical and rotated ellipses. |
| Initial windows | Both GLUT contexts returned gray pixels at all 400 expected dot centers. |
| Raster | Zero drag, unsnapped center, preview, release, second drag reset, boundary placement, red bounds, blue selection, resize and clear passed. |
| Fit | Ignored distant clicks, selection toggle, invalid and collinear inputs, G, C, E, edit invalidation and resize passed. |
| Visual inspection | Six OpenGL captures reviewed. The files in screenshots show the two initial grids, rasterization, selection and both fitted shapes. |

## Reproduction and limits

Run build.cmd test from the extracted directory or run msbuild Verify.proj /t:Test with Zig on PATH. The numerical tests run first. Each program then opens its real GLUT window and uses a timer to invoke the input handlers and read the OpenGL back buffer. Failed checks return a nonzero exit code. Images are written to build as BMP files.

These are automated event-handler and framebuffer tests. Live Windows input tests also verified dragging, replacing circles, point toggling, empty-selection feedback, G, E, C and Escape on the packaged programs. The Visual Studio 2013 v120 compiler and Windows SDK were unavailable, so the native .sln build was not executed. The included Win32 executables were built using the portable toolchain.

