#ifndef MODELOBJ_H
#define MODELOBJ_H

#include <model.h>
#include <glm/glm.hpp>


class ModelOBJ
{
public:
    ModelOBJ();
    Model model;
    glm::vec3 AABB[2];
    void findAABB();

};

#endif // MODELOBJ_H
