#ifndef SCENE_H
#define SCENE_H

#include <QOpenGLFunctions_4_3_Core>
#include <modelobj.h>

class Scene : public QOpenGLFunctions_4_3_Core
{
public:
    Scene();
    std::vector<ModelOBJ> models;

    void
    init(),
    addModel(ModelOBJ model);
};

#endif // SCENE_H
