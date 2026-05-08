#ifndef MYGLWIDGETSPHERES_H

#define MYGLWIDGETSPHERES_H

#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>

#include <iostream>

#include <QKeyEvent>



class MyGLWidgetSpheres : public QOpenGLWidget, QOpenGLFunctions_4_3_Core

{

Q_OBJECT

public:

    MyGLWidgetSpheres(QWidget *parent=0);

    ~MyGLWidgetSpheres();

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
    GLuint colorLoc, scaleLoc, resolutionLoc, modeLoc, halfWLoc, halfHLoc, lightPosLoc, shininessLoc, lightColorLoc;
    float halfW, halfH;
    QOpenGLShaderProgram *program;
    glm::vec2 resolution;
    glm::vec3 lightPosition;
    glm::vec3 lightColors;



public slots:
    void changeToRed(int red = 50);
    void changeMode1();
    void changeMode2();
    void changeMode3();
    void changeMode4();
    void showState(int s);
    void changeLightPos(int x);
    void changeShininess(int shininess);
    void changeLightR(int R);
    void changeLightG(int G);
    void changeLightB(int B);



};

#endif // MYGLWIDGETSPHERES_H
