#ifndef MYGLWIDGETSCENE_H
#define MYGLWIDGETSCENE_H

#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

#include <QKeyEvent>

#include <model.h>

#include <scene.h>



class MyGLWidgetScene : public QOpenGLWidget, QOpenGLFunctions_4_3_Core

{

Q_OBJECT

public:

    MyGLWidgetScene(QWidget *parent=0);

    ~MyGLWidgetScene();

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
    void createBuffers3();
    void loadShaders();
    void loadLightingShaders();
    void initGBuffer();
    void renderQuad();
    void modelTransform();
    GLuint vertexLoc, VAO1;
    GLuint colorLoc, scaleLoc, resolutionLoc, modeLoc, halfWLoc, halfHLoc, lightPosLoc, shininessLoc, lightColorLoc, TGLoc;
    int currentMode = 4;
    float halfW, halfH;
    QOpenGLShaderProgram *program;
    QOpenGLShaderProgram *lightingPassProgram = nullptr;
    GLuint gBuffer = 0;
    GLuint gPosition = 0, gNormal = 0, gAlbedoSpec = 0;
    GLuint rboDepth = 0;
    GLuint quadVAO = 0, quadVBO = 0;
    glm::vec2 resolution;
    glm::vec3 lightPosition;
    glm::vec3 lightColors;

    float fogDensity = 0.04f;
    float beamBrightness = 0.18f;
    float spotlightBrightness = 1.0f;
    float ambientBrightness = 1.0f;
    float spotlightAngle = 20.0f;

    Model model;
    Scene scene;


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
    //void toggleTexture(bool check);
    void changeFogDensity(int x);
    void changeBeamBrightness(int x);
    void changeSpotlightBrightness(int x);
    void changeAmbientBrightness(int x);
    void changeSpotlightAngle(int x);



};

#endif // MYGLWIDGETSCENE_H
