#include "scene.h"

Scene::Scene()
{

}

void Scene::init(bool scene)
{

    if(!scene)
    {
        std::cout << "entering init" << std::endl;
        ModelResource* test = new ModelResource("models/Patricio.obj");
        //ModelOBJ* test2 = new ModelOBJ("models/Patricio.obj");
        std::cout << "created model" << std::endl;
        test->init(":/model.vert", ":/model.frag");
        //test2->init(":/model.vert", ":/model.frag");
        std::cout << "initiated model" << std::endl;

        glm::mat4 TG(1.0);
        TG = glm::translate(TG, glm::vec3(0.0, 0.0, 0.0));
        //TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
        TG = glm::scale(TG, glm::vec3(1, 1, 1));
        TG = glm::translate(TG, -test->findCenter());

        std::cout << "created TG for the model" << std::endl;
        ModelInstance* testInstance = new ModelInstance();
        testInstance->setResource(test);
        testInstance->setTG(TG);



        std::cout << "set TG to the model" << std::endl;

    //    glm::mat4 TG2(1.0);
    //    TG2 = glm::translate(TG2, glm::vec3(0.0, 0.0, -3.0));
    //    TG2 = glm::rotate(TG2, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    //    TG2 = glm::scale(TG2, glm::vec3(1, 1, 1));
    //    TG2 = glm::translate(TG2, -test2->findCenter());
    //    test2->setTG(TG2);


        addModel(testInstance);
        //addModel(test2);
        std::cout << "Added model to the list" << std::endl;

        float radius = test->findRadius();
        std::cout << "radius: " << radius << std::endl;

        glm::vec3 obs = glm::vec3(0,0, radius + 4);
        std::cout << "OBS: (" << obs.x << ", " << obs.y << ", " << obs. z<< ")" << std::endl;
        glm::vec3 vrp = glm::vec3(0,0,0);
        std::cout << "VRP: (" << vrp.x << ", " << vrp.y << ", " << vrp. z<< ")" << std::endl;

        float distance = glm::distance(obs, vrp);
        std::cout << "Distance: " << distance << std::endl;
        float fov = 2 * glm::degrees(glm::asin(radius/distance));
        std::cout << "FOV: " << fov << std::endl;

        camera.init(obs, vrp, fov, 1);
        std::cout << "Initiated Camera" << std::endl;
        camera.setType(camera.cameraType::PERSPECTIVE);
        std::cout << "Set Camera type" << std::endl;
    }
    else
    {
        //implement how the scene would work
    }
}
void Scene::addModel(ModelInstance* model)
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

    for(ModelInstance* i : models)
    {
        i->getResource()->setProj(proj);
        std::cout << "set project matrix" << std::endl;
        i->getResource()->setView(view);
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
