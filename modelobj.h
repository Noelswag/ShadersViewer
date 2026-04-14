#ifndef MODELOBJ_H
#define MODELOBJ_H



#include <QOpenGLFunctions_4_3_Core>

#include <QOpenGLWidget>

#include <QOpenGLShaderProgram>

#include <QFile>

#include <glm/glm.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

#include <QKeyEvent>

#include <model.h>


class ModelOBJ : public QOpenGLFunctions_4_3_Core
{
public:
    ModelOBJ(std::string path);

    Model model;

    std::string
    vertPath,
    fragPath;

    glm::vec3 AABB[2];


    void
    computeAABB(),
    createBuffers(),
    loadShaders(),
    init(std::string _vertPath, std::string _fragPath),
    render(),
    setTG(glm::mat4 TG);

    QOpenGLShaderProgram *program;

    GLuint
    VAO1,
    vertexLoc,
    colorLoc,
    TGLoc;


};

#endif // MODELOBJ_H
