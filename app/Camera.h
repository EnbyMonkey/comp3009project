#pragma once
#include "defs.h"
#include "GL/glm/glm.hpp"
#include "GL/glm/gtc/matrix_transform.hpp"
#include "GL/glm/gtx/rotate_vector.hpp"

class Camera {
public:
    Camera();
    ~Camera();
    
   
    glm::vec3 getPosition();
    glm::mat4 getViewMatrix(glm::mat4 *viewMatrix);
    glm::mat4 getProjectionMatrix(glm::mat4 *projMatrix);
    
    
    void setCamera(glm::vec3 position, glm::vec3 lookAtPoint, glm::vec3 upVector);
    void setLookAtPoint(float x, float y, float z);
    void setPosition(float x, float y, float z);
    void setPosition(glm::vec3 dv);
    
    
    void rotate(int axis, float degrees);
    void translate(float x, float y, float z);
    void translate(glm::vec3 dv);
    void move(int dir, float units = 1);
    void zoomIn(float units = 1);
    void zoomOut(float units = 1);


private:
    glm::mat4 viewMat;
    glm::vec3 position;
    glm::vec3 upVector;
    glm::vec3 lookAtVector;

    //perspective projection fields
    glm::mat4 projMat;
    float fieldOfView;
    float aspectRatio;
    float nearPlane;
    float farPlane;
    
    //move these to defs only
    float moveSpeed;
    float rotateSpeed;
    float zoomSpeed;
    
    void updateViewMat();
};
