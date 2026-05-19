#ifndef MODELINSTANCE_H
#define MODELINSTANCE_H

#include <modelresource.h>
class ModelInstance
{
public:
    ModelInstance();
    ModelResource* resource;
    ModelResource* getResource();
    void setTG(glm::mat4 TG);
    glm::mat4 getTG() const;
    void setResource(ModelResource* _resource);
    void render();
    void createModelTransform(glm::vec3 targetPosition, float idealHeight, glm::vec3 rotationAxis, float degrees);


    glm::mat4 TG;

};

#endif // MODELINSTANCE_H
