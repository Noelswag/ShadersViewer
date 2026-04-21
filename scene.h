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
    init(),
    update(),
    render(),
    moveCameraForward(float dist),
    moveCameraUp(float dist),
    rotateCameraHorizontal(float angle),
    rotateCameraVertical(float angle),
    addModel(ModelOBJ* model);
    Camera camera;
};

#endif // SCENE_H
