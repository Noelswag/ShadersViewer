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



    void
    init(bool scene),
    update(),
    render(),
    createModelTransform(glm::vec3 targetPosition, float idealHeight),
    moveCameraForward(float dist),
    moveCameraUp(float dist),
    rotateCameraHorizontal(float angle),
    rotateCameraVertical(float angle),
    orbitCamera(float angle),
    addModel(ModelInstance* model),
    setCameraAspectRatio(float ra);
    Camera camera;
};

#endif // SCENE_H
