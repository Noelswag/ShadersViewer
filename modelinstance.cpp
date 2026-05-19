#include "modelinstance.h"

ModelInstance::ModelInstance()
{

}


void ModelInstance::setResource(ModelResource *_resource)
{
    resource = _resource;
}

void ModelInstance::setTG(glm::mat4 _TG)
{
    TG = _TG;
}

glm::mat4 ModelInstance::getTG() const
{
    return TG;
}

void ModelInstance::render()
{
    resource->render(TG);
}

ModelResource* ModelInstance::getResource()
{
    return resource;
}

void ModelInstance::createModelTransform(glm::vec3 targetPosition, float idealHeight, glm::vec3 rotationAxis, float degrees)
{
    float height = resource->findHeight();
    float scale = idealHeight / height;
    TG = glm::mat4(1.0f);
    TG = glm::translate(TG, targetPosition);
    TG = glm::rotate(TG, glm::radians(degrees), rotationAxis);
    TG = glm::scale(TG, glm::vec3(scale, scale, scale));
    TG = glm::translate(TG, -resource->findCenter());
    setTG(TG);
}



