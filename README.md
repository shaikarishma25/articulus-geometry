# Articulus | Circle rasterization and curve fitting

Two Win32 C++ applications based on the supplied Assignment.sln, Canvas and MyCanvas starter. For a local build, place the supplied 32-bit glut.h, glut32.lib and glut32.dll in Assignment/ before building. The public repository excludes the dependency files and compiled binaries. No freeglut or numerical library is needed.

## Run on Windows

Build from source first, or extract the complete submission ZIP if provided. Keep bin/glut32.dll beside the two programs. The applications open a console and one GLUT drawing window. Give the drawing window keyboard focus.

| Program | Interaction |
| --- | --- |
| bin/Raster.exe | Press the left mouse button at the desired center and drag to the boundary. Release to see the selected dots, thick blue original and thin red limits. Start another drag to replace it. |
| bin/Fit.exe | Click dots to toggle selection. Press G to fit a circle through three or more noncollinear points. With more than three points, the fit can be approximate. Press E for the optional ellipse using at least five independent points. |
| Both | C resets the grid. Esc closes the application. Resize the window to change the display scale. |

Try selecting three corners of a square, then press G. The center is halfway along the diagonal. For an ellipse, select dots around a wide oval, including points between the ends of its axes. A warning appears when the data cannot determine a stable result.

## Build with the supplied Visual Studio solution

Open Assignment.sln and select Release and Win32. The solution retains the v120 toolset from the supplied Visual Studio 2013 project. With a newer Visual Studio C++ installation, retarget the solution to the installed toolset and Windows SDK if prompted. Keep Win32 because the provided GLUT DLL is 32-bit. Build Solution, choose Raster or Fit as the startup project and press Ctrl+F5. The projects use the same sources, with FITTING defined only in Fit. Outputs go to bin/Release or bin/Debug, including the DLL.

## Build with VS Code and the portable toolchain

1. Open the extracted folder containing build.cmd using File > Open Folder.
2. Use Terminal > Run Task > Run Raster or Run Fit for the compiled programs. Build first when using this repository.
3. To rebuild on 64-bit Windows, have Zig 0.13.0 on PATH, or run the following once from Terminal > New Terminal with Node.js and npm installed. It installs a pinned compiler locally. It is not part of either program at runtime.

       npm.cmd ci --ignore-scripts --no-audit --no-fund

4. Close both programs and press Ctrl+Shift+B. This compiles the C++ sources for x86 Windows and links the supplied glut32.lib. The first build can take several minutes while the compiler prepares its C++ runtime.
5. To rebuild and test, run the following from the project root in PowerShell. The test windows close automatically.

       .\build.cmd test

6. Run either program again with the tasks or with .\bin\Raster.exe and .\bin\Fit.exe. Do not compile just main.cpp because both Canvas sources and GLUT are needed.

## Source guide

* Assignment/Canvas.cpp and Canvas.h retain the original window lifecycle, display and input dispatch. Motion events were added for dragging. Drawing accepts fractional positions, using an upper-left orthographic projection. The active canvas lives in main throughout the event loop.
* Assignment/MyCanvas.cpp and MyCanvas.h convert between grid coordinates and pixels, handle input and draw the results. Model.h keeps the current interaction and selection state.
* Assignment/Geometry.h implements the numerical algorithms explained in Algorithms.md. Tests.cpp and RenderTests.inl exercise the geometry and GLUT rendering.
* screenshots contains images read back from OpenGL. TestReport.md records verification and limitations.

## Provenance

The supplied starter project and GLUT files are the foundation. OpenAI Codex assisted with implementation, documentation and verification.

