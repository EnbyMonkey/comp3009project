#include "camera.h"


/** Constructor **/
Camera::Camera(): position(0.0,0.0,0.0), lookAtVector(0.0,0.0,100.0), upVector(0.0,1.0,0.0), moveSpeed(1), rotateSpeed(1), nearPlane(0.1), farPlane(1000), fieldOfView(60), aspectRatio(1.0) {
	viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
	projMat = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);
}

/** Deconstructor **/
Camera::~Camera() {}


/**
 * Update the view matrix
 */
void Camera::updateViewMat() {
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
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
Matrix4f Camera::getViewMatrix(Matrix4f *viewMatrix) {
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
Matrix4f Camera::getProjectionMatrix(Matrix4f *projMatrix) {
    if(projMatrix != NULL) *projMatrix = projMat;
    return projMat;
}

/**
* Get the current position of the camera
*
* @return
*   Camera position as a Vector3f
*/
Vector3f Camera::getPosition(void) { return position; }



/************************ SETTERS ************************/
/**
 * Set the camera's initial position parameters
 *
 * @params
 *   position       camera position
 *   lookAtPoint    point the camera is looking at
 *   upVector       camera up vector
 */
void Camera::setCamera(Vector3f position, Vector3f lookAtPoint, Vector3f upVector) {
    this->position = position;
    this->upVector = upVector;
    
    lookAtVector = lookAtPoint - position;
    lookAtVector.normalize();
    upVector.normalize();
    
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
    lookAtVector.x = x;
    lookAtVector.y = y;
    lookAtVector.z = z;
    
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
    position.x = x;
    position.y = y;
    position.z = z;
    
    updateViewMat();
}

/**
* Set the camera to a specific position via a vector
*
* @params
*   dv  vector specifying x y & z position
*/
void Camera::setPosition(Vector3f dv) {
    position.x = dv.x;
    position.y = dv.y;
    position.z = dv.z;
    
    updateViewMat();
}



/************************ TRANSFORMATIONS ************************/
/**
 * Rotate the camera
 *
 * @params
 *   dir        which direction to rotate (roll, pitch, yaw)
 *   degrees    how many degrees to rotate
 */
void Camera::rotate(int dir, float degrees) {
    Vector3f rotationVec;
    Matrix4f rotationMat;
    Vector4f u;
    degrees *= rotateSpeed;
    
    if(dir == ROLL) rotationVec = -lookAtVector;
    if(dir == PITCH) rotationVec = Vector3f::cross(lookAtVector, upVector);
    if(dir == YAW) rotationVec = upVector;
    
    //create rotation matrix
    rotationMat = Matrix4f::rotateVector(rotationVec, degrees, 1);
    
    //perform the rotation
    u = rotationMat * upVector;
    upVector = u.to3D();
    u = rotationMat * lookAtVector;
    lookAtVector = u.to3D();
    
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
void Camera::translate(Vector3f dv) {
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
    projMat = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);
}

/**
 * Zoom the camera out by changing the field of view
 *
 * @params
 *   units   how much to zoom the camera
 */
void Camera::zoomOut(float units) { zoomIn(-units); }
