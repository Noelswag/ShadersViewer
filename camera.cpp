#include "camera.h"

Camera::Camera()
{

}

void Camera::init()
{
    upVector = glm::vec3(0,1,0);
    fov = 90;
    zNear = 0.1;
    zFar = 1000;
    obs = glm::vec3(0,0,0);
    vrp = glm::vec3(0,0,1);
    l = -1;
    r = 1;
    b = -1;
    r = 1;

}

void Camera::setType(cameraType _type)
{
    type = _type;
}

void Camera::rotate(float angle)
{
    glm::mat4 m(1.0);
    m = glm::translate(m,obs);
    m = glm::rotate(m, (float)M_2_PI*(angle/360), glm::vec3(0,1,0));
    m = glm::translate(-m,obs);
    vrp = m * glm::vec4 (vrp,1);
}

void Camera::moveForward(float dist)
{
    glm::vec3 direction = glm::normalize(vrp - obs);
    obs = obs + (dist * direction);
    vrp = vrp + (dist * direction);
}

void Camera::moveUp(float dist)
{

}
