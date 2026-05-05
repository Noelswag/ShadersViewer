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
    void setResource(ModelResource* _resource);
    void render();


    glm::mat4 TG;

};

#endif // MODELINSTANCE_H
