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
    obs = glm::vec3(0,0,-3);
    vrp = glm::vec3(0,0,1);
    ra = 1;
    l = -1;
    r = 1;
    b = -1;
    t = 1;

}

void Camera::setType(cameraType _type)
{
    type = _type;
}

void Camera::rotateHorizontal(float angle)
{
    glm::mat4 m(1.0);
    m = glm::translate(m,obs);
    m = glm::rotate(m, (float)M_2_PI*(angle/360), glm::vec3(0,1,0));
    m = glm::translate(-m,obs);
    vrp = m * glm::vec4 (vrp,1);
}

void Camera::rotateVertical(float angle)
{
    glm::mat4 m(1.0);
    m = glm::translate(m,obs);
    m = glm::rotate(m, (float)M_2_PI*(angle/360), glm::vec3(1,0,0));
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
    glm:: vec3 direction = upVector;
    obs = obs + (dist * direction);
    vrp = vrp + (dist * direction);
}


void Camera::updatePerspective()
{
    proj = glm::perspective(glm::radians(fov), ra, zNear, zFar);
}

void Camera::updateOrthogonal()
{
    proj = glm::ortho(l,r,b,t,zNear,zFar);
}

void Camera::updateLookAt()
{
    view=glm::lookAt(obs,vrp,upVector);
}



glm::mat4 Camera::getViewMatrix()
{
    updateLookAt();
    return view;
}

glm::mat4 Camera::getProjMatrix()
{
    switch (type)
    {
        case cameraType::PERSPECTIVE:
        updatePerspective();
        break;
        case cameraType::ORTHOGONAL:
        updateOrthogonal();
        break;
    }
    return proj;
}
