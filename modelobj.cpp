#include "modelobj.h"

ModelOBJ::ModelOBJ()
{
    AABB[0].x = model.vertices()[0];
    AABB[0].y = model.vertices()[1];
    AABB[0].z = model.vertices()[2];

    AABB[1].x = model.vertices()[0];
    AABB[1].y = model.vertices()[1];
    AABB[1].z = model.vertices()[2];

}

void ModelOBJ::findAABB()
{
    //start by finding max x
    int vertexCount = model.vertices().size();
    for (int i = 0; i < vertexCount; i +=3)
    {
        if(model.vertices()[i] < AABB[0].x)
        {
            AABB[0].x = model.vertices()[i];
        }
        if(model.vertices()[i] > AABB[1].x)
        {
            AABB[0].x = model.vertices()[i];
        }

        if(model.vertices()[i+1] < AABB[0].y)
        {
            AABB[0].y = model.vertices()[i+1];
        }
        if(model.vertices()[i+1] > AABB[1].y)
        {
            AABB[0].y = model.vertices()[i+1];
        }

        if(model.vertices()[i+2] < AABB[0].z)
        {
            AABB[0].z = model.vertices()[i+2];
        }
        if(model.vertices()[i+2] > AABB[1].z)
        {
            AABB[0].z = model.vertices()[i+2];
        }
    }
}
