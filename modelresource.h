#ifndef MODELRESOURCE_H
#define MODELRESOURCE_H



#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

#include <QKeyEvent>

#include <model.h>


class ModelResource : public QOpenGLFunctions_4_3_Core
{
public:
    ModelResource(std::string path);

    Model model;

    std::string
    path,
    vertPath,
    fragPath;

    glm::vec3 AABB[2],
    findCenter(),
    findBase(),
    lightPos;

    glm::mat4 proj, view;

    float findRadius();
    float findHeight();
    bool useTexture = true; 
    bool useNormal = true;

    void
    computeAABB(),
    createBuffers(),
    loadShaders(),
    setUseTexture(bool use),
    setUseNormal(bool use),
    setProj(glm::mat4 _proj),
    setView(glm::mat4 _view),
    setlightPos(glm::vec3 _lightpos),
    init(std::string _vertPath, std::string _fragPath),
    render(glm::mat4 TG);

    QOpenGLShaderProgram program;

    GLuint
    VAO1,
    vertexLoc,
    colorLoc,
    normalLoc,
    tangentLoc,
    bitangentLoc,
    matambLoc,
    matspecLoc,
    matshinLoc,
    texCoordLoc,
    TGLoc,
    projLoc,
    viewLoc,
    hasTextureLoc,
    texMapLoc,
    textureID,
    bumpID,
    hasBumpMapLoc,
    bumpMapLoc,
    lightPosLoc;


};

#endif // MODELRESOURCE_H
