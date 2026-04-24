#include "scene.h"

Scene::Scene()
{

}

void Scene::init()
{
    std::cout << "entering init" << std::endl;
    ModelOBJ* test = new ModelOBJ("models/HomerProves.obj");
    ModelOBJ* test2 = new ModelOBJ("models/Patricio.obj");
    std::cout << "created model" << std::endl;
    test->init(":/model.vert", ":/model.frag");
    test2->init(":/model.vert", ":/model.frag");
    std::cout << "initiated model" << std::endl;
    glm::mat4 TG(1.0);
    TG = glm::translate(TG, glm::vec3(0.0, 0.0, 1.0));
    TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG = glm::scale(TG, glm::vec3(1, 1, 1));
    std::cout << "created TG for the model" << std::endl;
    test->setTG(TG);
    glm::mat4 TG2(1.0);
    TG2 = glm::translate(TG2, glm::vec3(0.0, 0.0, 1.0));
    TG2 = glm::rotate(TG2, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG2 = glm::scale(TG2, glm::vec3(1, 1, 1));
    test2->setTG(TG2);

    std::cout << "set TG to the model" << std::endl;
    addModel(test);
    addModel(test2);
    std::cout << "Added model to the list" << std::endl;
    camera.init(glm::vec3(0,0,0), glm::vec3(0,0,1), 90, 1);
    std::cout << "Initiated Camera" << std::endl;
    camera.setType(camera.cameraType::PERSPECTIVE);
    std::cout << "Set Camera type" << std::endl;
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

void Scene::rotateCameraHorizontal(float angle)
{
    camera.rotateHorizontal(angle);
}

void Scene::orbitCamera(float angle)
{
    camera.orbit(angle);
}

void Scene::rotateCameraVertical(float angle)
{
    camera.rotateVertical(angle);
}

void Scene::render()
{
    std::cout << "entered render" << std::endl;

    glm::mat4 proj = camera.getProjMatrix();
    std::cout << "obtained project matrix" << std::endl;
    glm::mat4 view = camera.getViewMatrix();
    std::cout << "obtained view matrix" << std::endl;

    for(ModelOBJ* i : models)
    {
        i->setProj(proj);
        std::cout << "set project matrix" << std::endl;
        i->setView(view);
        std::cout << "set view matrix" << std::endl;
        i->render();
        std::cout << "rendered item" << std::endl;

    }
}

void Scene::update()
{

}

void Scene::setCameraAspectRatio(float ra)
{
    camera.setAspectRatio(ra);
}
