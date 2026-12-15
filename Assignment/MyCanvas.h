#pragma once
#include "Canvas.h"
#include "Model.h"

class MyCanvas : public Canvas
{
public:
    void display() override;
    void reshape(GLuint width, GLuint height) override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMotion(int x, int y) override;
    int runTests();
private:
    Model model;
    double spacing = 1, left = 0, top = 0;
    Point pixel(Point gridPoint) const;
    Point logical(int x, int y) const;
    void render();
    void drawEllipse(Point center);
    bool capture(const char* path);
};
