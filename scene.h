#ifndef SCENE_H
#define SCENE_H

#include <QOpenGLFunctions_4_3_Core>
#include <modelinstance.h>
#include <camera.h>

class Scene : public QOpenGLFunctions_4_3_Core
{
public:
    Scene();
    std::vector<ModelInstance*> models;
    std::vector<ModelResource*> resources;


    glm::vec3 lightPosition;

    void toggleTexture(bool use);
    void
    init(bool scene),
    update(),
    render(),
    moveCameraForward(float dist),
    moveCameraUp(float dist),
    rotateCameraHorizontal(float angle),
    rotateCameraVertical(float angle),
    orbitCamera(float angle),
    addModel(ModelInstance* model),
    addResource(ModelResource* resource),
    setCameraAspectRatio(float ra);
    Camera camera;
};

#endif // SCENE_H
