#include "Camera.h"


/** Constructor **/
Camera::Camera():
    position(0.0, 0.0, 0.0),
    lookAtVector(0.0, 0.0, 100.0),
    upVector(0.0,1.0,0.0),
    moveSpeed(1),  //these will be in def later
    rotateSpeed(glm::pi<float>() / 12),
    zoomSpeed(1),
    nearPlane(NEAR_PLANE),
    farPlane(FAR_PLANE),
    fieldOfView(60),
    aspectRatio(1.0) //change to window size (define?)
{
    viewMat = glm::lookAt(position, glm::vec3(0), upVector);
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}

Camera::Camera(glm::vec3 position, glm::vec3 lookAtPoint, glm::vec3 upVector):
    moveSpeed(1),  //these will be in def later
    rotateSpeed(glm::pi<float>() / 12),
    zoomSpeed(1),
    nearPlane(NEAR_PLANE),
    farPlane(FAR_PLANE),
    fieldOfView(60),
    aspectRatio(1.0) //change to window size (define?)
{
    setCamera(position, lookAtPoint, upVector);
    
    viewMat = glm::lookAt(position, lookAtPoint, upVector);
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}

/** Deconstructor **/
Camera::~Camera() {}


/**
 * Update the view matrix
 */
void Camera::updateViewMat() {
    viewMat = glm::lookAt(position, glm::vec3(0, 0, 0), upVector);
}



/************************ GETTERS ************************/
/**
 * Get the view matrix of the camera
 *
 * @params
 *   viewMatrix     pointer to a view matrix
 * @return
 *   the camera's view matrix
 */
glm::mat4 Camera::getViewMatrix(glm::mat4 *viewMatrix) {
    if(viewMatrix != NULL) *viewMatrix = viewMat;
    return viewMat;
}


/**
 * Get the projection matrix of the camera
 *
 * @params
 *   projMatrix     pointer to a projection matrix
 * @return
 *   the camera's projection matrix
 */
glm::mat4 Camera::getProjectionMatrix(glm::mat4 *projMatrix) {
    if(projMatrix != NULL) *projMatrix = projMat;
    return projMat;
}

/**
* Get the current position of the camera
*
* @return
*   Camera position as a vector
*/
glm::vec3 Camera::getPosition(void) { return position; }

/**
* Get the 8 vertices of the frustum in world space
*
* @return
*   Frustum vertices as vector array
*/
std::vector<glm::vec3> Camera::getFrustumVertices() {
    // first, calculate vertices in camera space   
    // the near and far x,y,z values
    float nx, ny, nz, fx, fy, fz;
    nz = NEAR_PLANE;
    fz = FAR_PLANE;

    float fovy = glm::tan(glm::radians(fieldOfView / 2));
    ny = nz / fovy;
    fy = fz / fovy;

    float fovx = glm::tan(aspectRatio * glm::radians(fieldOfView / 2));
    nx = nz / fovx;
    fx = fz / fovx;

    std::cout << nx << std::endl << ny << std::endl << nz << std::endl;
    std::cout << fx << std::endl << fy << std::endl << fz << std::endl;

    // the 8 frustum vertices
    glm::vec3 ntl, ntr, nbl, nbr, ftl, ftr, fbl, fbr;

    ntl = glm::vec3(-nx, ny, -nz);
    ntr = glm::vec3(nx, ny, -nz);
    nbl = glm::vec3(-nx, -ny, -nz);
    nbr = glm::vec3(nx, -ny, -nz);
    ftl = glm::vec3(-fx, fy, -fz);
    ftr = glm::vec3(fx, fy, -fz);
    fbl = glm::vec3(-fx, -fy, -fz);
    fbr = glm::vec3(fx, -fy, -fz);

    // add vertices to array
    std::vector<glm::vec3> camera_space_vtx;
    camera_space_vtx.push_back(ntl);
    camera_space_vtx.push_back(ntr);
    camera_space_vtx.push_back(nbl);
    camera_space_vtx.push_back(nbr);
    camera_space_vtx.push_back(ftl);
    camera_space_vtx.push_back(ftr);
    camera_space_vtx.push_back(fbl);
    camera_space_vtx.push_back(fbr);

    // compute the inverse camera view transformation
    glm::mat4 inv = glm::inverse(viewMat);
    std::vector<glm::vec3> world_space_vtx;

    // apply the inverse to transform vertices to world space
    for (int i = 0; i < camera_space_vtx.size(); ++i) {
        world_space_vtx.push_back(glm::vec3(inv * glm::vec4(camera_space_vtx[i],1)));
    }

    
    return world_space_vtx;
}


/************************ SETTERS ************************/
/**
 * Set the camera's initial position parameters
 *
 * @params
 *   position       camera position
 *   lookAtPoint    point the camera is looking at
 *   upVector       camera up vector
 */
void Camera::setCamera(glm::vec3 position, glm::vec3 lookAtPoint, glm::vec3 upVector) {
    this->position = position;
    this->upVector = glm::normalize(upVector);
    //this->lookAtVector = glm::normalize(lookAtPoint - position);
    
    updateViewMat();
}


/**
 * Set the camera look at vector
 *
 * @params
 *   x - new lookAt x position
 *   y - new lookAt y position
 *   z - new lookAt z position
 */
void Camera::setLookAtPoint(float x, float y, float z) {
    //lookAtVector = glm::vec3(x, y, z) - position;
    updateViewMat();
}


/**
* Set the camera's position to a specific position via xyz values
*
* @params
*   x  new x position
*   y  new y position
*   z  new z position
*/
void Camera::setPosition(float x, float y, float z) {
    position = glm::vec3(x, y, z);
    updateViewMat();
}

/**
* Set the camera to a specific position via a vector
*
* @params
*   dv  vector specifying x y & z position
*/
void Camera::setPosition(glm::vec3 dv) {
    position = dv;
    updateViewMat();
}


/**
* Set the camera aspect ratio (for window resize)
*
* @params
*   ratio  new aspect ratio
*/
void Camera::setAspectRatio(float ratio) {
    aspectRatio = ratio;
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}



/************************ TRANSFORMATIONS ************************/
/**
 * Rotate the camera
 *
 * @params
 *   axis       which axis to rotate (roll, pitch, yaw)
 *   degrees    how many degrees to rotate
 */
void Camera::rotate(int axis, float degrees) {
    glm::vec3 rotationVec;
    degrees *= rotateSpeed; // rotateSpeed is already in degrees
    
    if(axis == ROLL) rotationVec = -lookAtVector;
    if(axis == PITCH) rotationVec = glm::cross(lookAtVector, upVector);
    if(axis == YAW) rotationVec = upVector;
    
    //lookAtVector = glm::rotate(lookAtVector, glm::radians(degrees), rotationVec);
    upVector = glm::rotate(upVector, degrees, rotationVec);
    position = glm::rotate(position, degrees, rotationVec);

    
    updateViewMat();
}


/**
* Translate the camera's position via xyz values
*
* @params
*   dx  translation in the x direction
*   dy  translation in the y direction
*   dz  translation in the z direction
*/
void Camera::translate(float dx, float dy, float dz) {
    position.x += dx;
    position.y += dy;
    position.z += dz;
    
    updateViewMat();
}


/**
* Translate the camera's position via vector
*
* @params
*   dv  vector specifying x y & z translation
*/
void Camera::translate(glm::vec3 dv) {
    position.x += dv.x;
    position.y += dv.y;
    position.z += dv.z;
    
    updateViewMat();
}


/**
 * Move the camera along its axis
 *
 * @params
 *   dir     which direction to move in (forwards, backwards, left, or right)
 *   units   how far to move
 */
void Camera::move(int dir, float units) {
    units *= moveSpeed;
    
    if(dir == RIGHT) position.x += units;
    if(dir == LEFT) position.x -= units;
    if(dir == UP) position += upVector * units;
    if(dir == DOWN) position -= upVector * units;
    if(dir == FORWARDS) position += lookAtVector * units;
    if(dir == BACKWARDS) position -= lookAtVector * units;
    
    updateViewMat();
}


/**
 * Zoom the camera in by changing the field of view
 *
 * @params
 *   units   how much to zoom the camera
 */
void Camera::zoomIn(float units) {
    //update the size of the field of view
    fieldOfView -= units;
    if(fieldOfView < 10) fieldOfView = 10;

    //update the projection matrix
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}

/**
 * Zoom the camera out by changing the field of view
 *
 * @params
 *   units   how much to zoom the camera
 */
void Camera::zoomOut(float units) { zoomIn(-units); }
