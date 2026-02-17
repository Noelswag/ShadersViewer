#include "myglwidget.h"

MyGLWidget::MyGLWidget(QWidget* parent):QOpenGLWidget(parent)

{

}

MyGLWidget::~MyGLWidget()

{

}

void MyGLWidget::initializeGL()

{
    initializeOpenGLFunctions();
    glClearColor(0.5, 0.7, 1.0, 1.0);
}

void MyGLWidget::paintGL()

{

}

void MyGLWidget::changeToRed(int red)
{
    makeCurrent();
    glClearColor(float(red)/100.0f, 0, 0, 1.0);
    update();
}
void MyGLWidget::resizeGL(int width, int height)

{

}
