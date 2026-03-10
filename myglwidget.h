#ifndef MYGLWIDGET_H

#define MYGLWIDGET_H

#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>

#include <iostream>

#include <QKeyEvent>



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

    virtual void keyPressEvent ( QKeyEvent * e );

    //virtual void mousePressEvent (QMouseEvent * e);

    virtual void mouseMoveEvent (QMouseEvent * e);


private:

    void createBuffers();
    void createBuffers2();
    void loadShaders();
    GLuint vertexLoc, VAO1;
    GLuint colorLoc, scaleLoc, resolutionLoc, modeLoc, halfWLoc, halfHLoc;
    float halfW, halfH;
    QOpenGLShaderProgram *program;
    glm::vec2 resolution;


public slots:
    void changeToRed(int red = 50);
    void changeMode1();
    void changeMode2();
    void changeMode3();
    void changeMode4();
    void showState(int s);



};

#endif // MYGLWIDGET_H
