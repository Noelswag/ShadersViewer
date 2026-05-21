#include "modelinstance.h"
#include <algorithm>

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
    float scale = 1.0f;
    if (height > 0.0001f)
    {
        scale = idealHeight / height;
    }
    else
    {
        // Fallback for flat planes: scale based on the maximum dimension of the bounding box
        glm::vec3 diff = resource->AABB[1] - resource->AABB[0];
        float maxDim = std::max(diff.x, std::max(diff.y, diff.z));
        if (maxDim > 0.0001f)
        {
            scale = idealHeight / maxDim;
        }
    }
    TG = glm::mat4(1.0f);
    TG = glm::translate(TG, targetPosition);
    TG = glm::rotate(TG, glm::radians(degrees), rotationAxis);
    TG = glm::scale(TG, glm::vec3(scale, scale, scale));
    TG = glm::translate(TG, -resource->findCenter());
    setTG(TG);
}



