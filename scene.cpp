#include "scene.h"

Scene::Scene()
{

}

void Scene::init()
{
    ModelOBJ test("models/HomerProves.obj");
    glm::mat4 TG(1.0);
    TG = glm::translate(TG, glm::vec3(0.0, 0.0, 0.0));
    TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG = glm::scale(TG, glm::vec3(0.1, 0.1, 0.1));
    test.setTG(TG);
    addModel(test);
}
void Scene::addModel(ModelOBJ model)
{
    models.push_back(model);
}
