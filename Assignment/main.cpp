#include "MyCanvas.h"
#include <stdio.h>
#include <string.h>

static void verify(int)
{
    MyCanvas& canvas = static_cast<MyCanvas&>(Canvas::GetInstance());
    int result = canvas.runTests();
    if (result) printf("Failed at RenderTests.inl line %d\n", result);
    else printf("%s GLUT checks passed\n", fitting ? "Fit" : "Raster");
    exit(result);
}

int main(int argc, char** argv)
{
    bool test = argc == 2 && strcmp(argv[1], "--test") == 0;
    glutInit(&argc, argv);
    MyCanvas canvas;
    canvas.create(660, 660, fitting ? "Fit | G circle   E ellipse   C clear" : "Raster | Drag to draw   C clear");
    if (test) glutTimerFunc(250, verify, 0);
    glutMainLoop();
    return 0;
}
