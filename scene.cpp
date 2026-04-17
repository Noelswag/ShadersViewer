#include "scene.h"

Scene::Scene()
{

}

void Scene::init()
{
    ModelOBJ* test = new ModelOBJ("models/HomerProves.obj");
    test->init(":/model.vert", ":/model.frag");
    glm::mat4 TG(1.0);
    TG = glm::translate(TG, glm::vec3(0.0, 0.0, 1.0));
    TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG = glm::scale(TG, glm::vec3(0.1, 0.1, 0.1));
    test->setTG(TG);
    addModel(test);
    camera.init();
    camera.setType(camera.cameraType::PERSPECTIVE);
}
void Scene::addModel(ModelOBJ* model)
{
    models.push_back(model);
}

void Scene::moveCameraForward(float dist)
{
    camera.moveForward(dist);
}

void Scene::moveCameraUp(float dist)
{
    camera.moveUp(dist);
}

void Scene::rotateCamera(float angle)
{
    camera.rotate(angle);
}
