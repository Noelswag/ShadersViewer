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
    b,
    t;
    enum cameraType
    {
        PERSPECTIVE,
        ORTHOGONAL
    };
    cameraType type;

    glm::vec3
    obs,
    vrp,
    initialvrp,
    upVector;

    glm::mat4
    view,
    proj,
    getViewMatrix(),
    getProjMatrix();

    void
    moveForward(float dist),
    moveUp(float dist),
    rotateHorizontal(float angle),
    rotateVertical(float angle),
    orbit(float angle),
    init(glm::vec3 _obs, glm::vec3 _vrp, float _fov, float _ra),
    setAspectRatio(float _ra),
    updatePerspective(),
    updateOrthogonal(),
    updateLookAt(),
    setType(cameraType _type);
};

#endif // CAMERA_H
