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
    float offset = 0;


    glm::vec3 lightPosition;
    float radius;

    void toggleTexture(bool use);
    void toggleNormalMap(bool use);
    void
    init(bool scene),
    initAsModelViewer(std::string path = "models/ember.obj"),
    initAsSceneViewer(),
    update(),
    render(),
    moveCameraForward(float dist),
    moveCameraUp(float dist),
    rotateCameraHorizontal(float angle),
    rotateCameraVertical(float angle),
    orbitCamera(float angle),
    addModel(ModelInstance* model),
    addResource(ModelResource* resource),
    setOffset(int offset),
    setCameraAspectRatio(float ra),
    setlightPosition();
    Camera camera;
};

#endif // SCENE_H
