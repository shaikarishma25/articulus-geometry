#include "MyCanvas.h"
#include <stdio.h>
#include <ctype.h>

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    // Keep one grid interval of margin on each side, even after resizing.
    spacing = fmax(1.0, fmin(double(width), double(height)) / (geo::side + 1));
    double span = (geo::side - 1) * spacing;
    left = (width - span) / 2;
    top = (height - span) / 2;
}

Point MyCanvas::pixel(Point p) const
{
    return Point{left + p.x * spacing, top + p.y * spacing};
}

Point MyCanvas::logical(int x, int y) const
{
    return Point{(x - left) / spacing, (y - top) / spacing};
}

void MyCanvas::display()
{
    render();
    swapBuffers();
}

void MyCanvas::drawEllipse(Point center)
{
    const geo::Curve& curve = model.curve;
    const double c = cos(curve.angle), s = sin(curve.angle);
    glColor3ub(0, 0, 255);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; ++i) {
        double t = i * 6.283185307179586 / 360;
        double x = spacing * curve.a * cos(t), y = spacing * curve.b * sin(t);
        glVertex2d(center.x + 0.5 + x*c - y*s, center.y + 0.5 + x*s + y*c);
    }
    glEnd();
}

void MyCanvas::render()
{
    clear();
    glPointSize(float(fmax(1.0, fmin(12.0, spacing * 0.42))));
    for (int i = 0; i < geo::count; ++i) {
        Point p = pixel(geo::grid(i));
        if (model.selected.on[i]) drawPoint(float(p.x), float(p.y), 0, 0, 255);
        else drawPoint(float(p.x), float(p.y), 190, 190, 190);
    }

    if (model.visible) {
        Point p = pixel(model.curve.center);
        glLineWidth(3.0f);
        if (model.ellipse) drawEllipse(p);
        else drawCircle(float(p.x), float(p.y), float(model.curve.a * spacing), 0, 0, 255);
        glLineWidth(1.5f);
        if (!fitting && model.selected.size) {
            drawCircle(float(p.x), float(p.y), float(model.selected.inner * spacing), 255, 0, 0);
            drawCircle(float(p.x), float(p.y), float(model.selected.outer * spacing), 255, 0, 0);
        }
        glLineWidth(1.0f);
    }
    if (model.warning) {
        glColor3ub(145, 32, 30);
        glRasterPos2i(8, 15);
        for (const char* p = model.warning; *p; ++p)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
    }
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) return;
    if (state == GLUT_DOWN) model.down(logical(x, y));
    else model.move(logical(x, y), true);
    refresh();
}

void MyCanvas::onMotion(int x, int y)
{
    if (!model.dragging) return;
    model.move(logical(x, y), false);
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27) exit(0);
    model.key(toupper(key));
    refresh();
}

#include "RenderTests.inl"
