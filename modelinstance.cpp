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

void ModelInstance::render()
{
    resource->render(TG);
}

ModelResource* ModelInstance::getResource()
{
    return resource;
}


