#ifndef CAMERA_H
#define CAMERA_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>



class Camera
{
public:
    Camera();
    float
    fov,
    zNear,
    zFar,
    ra,
    l,
    r,
    b;
    enum cameraType
    {
        PERSPECTIVE,
        ORTHOGONAL
    };
    cameraType type;

    glm::vec3
    obs,
    vrp,
    upVector;

    glm::mat4
    view,
    proj,
    getViewMatrix(),
    getProjMatrix();

    void
    moveForward(float dist),
    moveUp(float dist),
    rotate(float angle),
    init(),
    setType(cameraType _type);
};

#endif // CAMERA_H
