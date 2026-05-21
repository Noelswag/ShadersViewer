#include "scene.h"

Scene::Scene()
{

}

void Scene::init(bool scene)
{

    lightPosition = glm::vec3(0,1,-20);

    if(!scene)
    {
        initAsModelViewer();
    }
    else
    {
        initAsSceneViewer();
    }
}
void Scene::addModel(ModelInstance* model)
{
    models.push_back(model);
}

void Scene::addResource(ModelResource* resource)
{
    resources.push_back(resource);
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
        i->getResource()->setlightPos(lightPosition);
        std::cout << "set light position" << std::endl;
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

void Scene::toggleTexture(bool use)
{
    for(ModelResource* r : resources)
    {
        r->setUseTexture(use);
    }
}

void Scene::toggleNormalMap(bool use)
{
    for(ModelResource* r : resources)
    {
        r->setUseNormal(use);
    }
}

void Scene::setOffset(int _offset)
{
    offset= _offset;
    setlightPosition();
}

void Scene::setlightPosition()
{
    lightPosition = glm::vec3(offset * radius, radius + radius/2, radius+ radius/2);
    std::cout << "set light position at " << lightPosition.x << ", " << lightPosition.y << ", " << lightPosition.z << ", " << std::endl;
}

void Scene::initAsModelViewer(std::string path)
{
    // Clear any previously loaded instances and resources
    for (ModelInstance* m : models)   delete m;
    models.clear();
    for (ModelResource* r : resources) delete r;
    resources.clear();

    std::cout << "entering init" << std::endl;
    ModelResource* test = new ModelResource(path);
    addResource(test);
    //ModelOBJ* test2 = new ModelOBJ("models/Patricio.obj");
    std::cout << "created model" << std::endl;
    test->init(":/model.vert", ":/model.frag");
    //test2->init(":/model.vert", ":/model.frag");
    std::cout << "initiated model" << std::endl;

    glm::mat4 TG(1.0);
    TG = glm::translate(TG, glm::vec3(0.0, 0.0, 0.0));
    //TG = glm::rotate(TG, (float)M_PI/2, glm::vec3(1.0,0.0,0.0));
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

    radius = test->findRadius();
    std::cout << "radius: " << radius << std::endl;
    setlightPosition();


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

void Scene::initAsSceneViewer()
{
    std::cout << "entering init" << std::endl;
    lightPosition = glm::vec3(0.0f, 4.0f, 0.0f);

    ModelResource* test1 = new ModelResource("models/ember.obj");
    addResource(test1);
    ModelResource* lamp = new ModelResource("models/Lamp.obj");
    addResource(lamp);

    ModelResource* brickWall = new ModelResource("models/BrickWall.obj");
    addResource(brickWall);
    std::cout << "created models" << std::endl;

    test1->init("gbuffer.vert", "gbuffer.frag");
    lamp->init("gbuffer.vert", "gbuffer.frag");
    brickWall->init("gbuffer.vert", "gbuffer.frag");
    std::cout << "initialised models" << std::endl;

    glm::mat4 TG1_1(1.0);
    TG1_1 = glm::translate(TG1_1, glm::vec3(1.0, 0.0, 0.0));
    //TG1 = glm::rotate(TG1, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG1_1 = glm::scale(TG1_1, glm::vec3(1, 1, 1));
    TG1_1 = glm::translate(TG1_1, -test1->findCenter());

    glm::mat4 TG1_2(1.0);
    TG1_2 = glm::translate(TG1_2, glm::vec3(-1.0, 0.0, 0.0));
    //TG1 = glm::rotate(TG1, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG1_2 = glm::scale(TG1_2, glm::vec3(1, 1, 1));
    TG1_2 = glm::translate(TG1_2, -test1->findCenter());


    glm::mat4 TG2_1(1.0);
    TG2_1 = glm::translate(TG2_1, glm::vec3(0.0, 0.0, 0.0));
    //TG1 = glm::rotate(TG1, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    TG2_1 = glm::scale(TG2_1, glm::vec3(0.5, 0.5, 0.5));
    TG2_1 = glm::translate(TG2_1, -lamp->findCenter());


    std::cout << "created TG for the instances" << std::endl;

    ModelInstance* testInstance1_1 = new ModelInstance();
    testInstance1_1->setResource(test1);

    ModelInstance* testInstance1_2 = new ModelInstance();
    testInstance1_2->setResource(test1);

    ModelInstance* lampCeiling = new ModelInstance();
    lampCeiling->setResource(lamp);

    ModelInstance* brickWallFloor = new ModelInstance();
    brickWallFloor->setResource(brickWall);
    ModelInstance* brickWallCeiling = new ModelInstance();
    brickWallCeiling->setResource(brickWall);
    ModelInstance* brickWallLeft = new ModelInstance();
    brickWallLeft->setResource(brickWall);
    ModelInstance* brickWallRight = new ModelInstance();
    brickWallRight->setResource(brickWall);
    ModelInstance* brickWallBack = new ModelInstance();
    brickWallBack->setResource(brickWall);
    ModelInstance* brickWallFront = new ModelInstance();
    brickWallFront->setResource(brickWall);
    std::cout << "created instances of the models" << std::endl;

    //testInstance1_1->setTG(TG1_1);
    testInstance1_1->createModelTransform(glm::vec3(1.0, 0.0, 0.0), 1.0, glm::vec3(0, 1, 0), 0);
    testInstance1_2->createModelTransform(glm::vec3(-3.0, -2.0, 0.0), 1.0, glm::vec3(0, 1, 0), 0);
    lampCeiling->createModelTransform(glm::vec3(0.0f, 4.0f, 0.0f), 2.0f, glm::vec3(0, 1, 0), 0);

    brickWallFloor->createModelTransform(glm::vec3(0.0, -5.0, 0.0), 10, glm::vec3(0, 1, 0), 0);
    brickWallCeiling->createModelTransform(glm::vec3(0.0, 5.0, 0.0), 10, glm::vec3(1, 0, 0), 180);
    brickWallLeft->createModelTransform(glm::vec3(-5.0, 0.0, 0.0), 10, glm::vec3(0, 0, 1), 90);
    brickWallRight->createModelTransform(glm::vec3(5.0, 0.0, 0.0), 10, glm::vec3(0, 0, 1), -90);
    brickWallBack->createModelTransform(glm::vec3(0.0, 0.0, 5.0), 10, glm::vec3(1, 0, 0), 90);
    brickWallFront->createModelTransform(glm::vec3(0.0, 0.0, -5.0), 10, glm::vec3(1, 0, 0), -90);

    std::cout << "set TGs to the instances" << std::endl;

    addModel(testInstance1_1);
    addModel(testInstance1_2);
    addModel(lampCeiling);
    addModel(brickWallFloor);
    addModel(brickWallCeiling);
    addModel(brickWallLeft);
    addModel(brickWallRight);
    addModel(brickWallBack);
    addModel(brickWallFront);



    std::cout << "added instances to the list" << std::endl;

    glm::vec3 obs = glm::vec3(0.0f, 3.0f, 4.5f);

    glm::vec3 vrp = glm::vec3(0.0f, -1.5f, -5.0f);

    camera.init(obs, vrp, 80.0f, 1);
    camera.initialvrp = glm::vec3(0.0f, vrp.y, 0.0f);
    std::cout << "Initiated Camera" << std::endl;
    camera.setType(camera.cameraType::PERSPECTIVE);
    std::cout << "Set Camera type" << std::endl;
}
