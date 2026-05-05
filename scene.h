#ifndef SCENE_H
#define SCENE_H

#include <QOpenGLFunctions_4_3_Core>
#include <modelobj.h>
#include <camera.h>

class Scene : public QOpenGLFunctions_4_3_Core
{
public:
    Scene();
    std::vector<ModelOBJ*> models;



    void
    init(bool scene),
    update(),
    render(),
    moveCameraForward(float dist),
    moveCameraUp(float dist),
    rotateCameraHorizontal(float angle),
    rotateCameraVertical(float angle),
    orbitCamera(float angle),
    addModel(ModelOBJ* model),
    setCameraAspectRatio(float ra);
    Camera camera;
};

#endif // SCENE_H
