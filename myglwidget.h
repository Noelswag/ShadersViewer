#ifndef MYGLWIDGET_H

#define MYGLWIDGET_H

#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>


class MyGLWidget : public QOpenGLWidget, QOpenGLFunctions_4_3_Core

{

Q_OBJECT

public:

    MyGLWidget(QWidget *parent=0);

    ~MyGLWidget();

protected:

    void initializeGL();

    void paintGL();

    void resizeGL(int width, int height);

private:

    void createBuffers();
    void loadShaders();
    GLuint vertexLoc, VAO1;
    GLuint colorLoc, scaleLoc, resolutionLoc, modeLoc;
    QOpenGLShaderProgram *program;


public slots:
    void changeToRed(int red = 50);
    void changeMode1();
    void changeMode2();
    void changeMode3();
    void changeMode4();



};

#endif // MYGLWIDGET_H
