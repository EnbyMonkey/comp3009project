#include "camera.h"


/** Constructor **/
Camera::Camera(): position(0.0,0.0,0.0), lookAtVector(0.0,0.0,100.0), upVector(0.0,1.0,0.0), speed(0), nearPlane(0.1), farPlane(1000), fieldOfView(60), aspectRatio(1.0) {
	viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
	projMat = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);
}

/** Deconstructor **/
Camera::~Camera() {}


/******************************************************************/

/**
 * Perform a roll rotation
 *
 * @params
 *     degrees  the number of degrees to rotate
 */
void Camera::roll(float degrees) {
    Vector3f rotationVec = -lookAtVector;
    updateOrientation(rotationVec, degrees);
}


/**
 * Perform a pitch rotation
 *
 * @params
 *     degrees  the number of degrees to rotate
 */
void Camera::pitch(float degrees) {
    Vector3f rotationVec = Vector3f::cross(lookAtVector, upVector);
    updateOrientation(rotationVec, degrees);
}

/**
* Perform a yaw rotation
*
* @params
*     degrees  the number of degrees to rotate
*/
void Camera::yaw(float degrees) {
    Vector3f rotationVec = upVector;
    updateOrientation(rotationVec, degrees);
}

/**
 * Perform a rotation by updating the camera's up vector
 *
 * @params
 *  rotationVec   rotation vector - defines rotation direction
 *  degrees       the number of degrees to rotate
 */
void Camera::updateOrientation(Vector3f rotationVec, float degrees) {
    Matrix4f rotationMat;
    Vector4f u;
    Vector3f xaxis;
    
    //create rotation matrix
    rotationMat = Matrix4f::rotateVector(rotationVec, degrees, 1);
    
    //perform the rotation
    u = rotationMat * upVector;
    upVector = u.to3D();
    u = rotationMat * lookAtVector;
    lookAtVector = u.to3D();

    //update the upVector
    xaxis = Vector3f::cross(upVector, lookAtVector);
    upVector = Vector3f::cross(lookAtVector, xaxis);
    upVector.normalize();
    lookAtVector.normalize();
}


/******************************************************************/
/**
* Get the current position of the camera
*
* @return
*     Camera position as a Vector3f
*/
Vector3f Camera::getPosition(void) { return position; }


/**
* Get the lookAt point of the camera
*
* @return
*     Camera lookAt point as a Vector3f
*/
//Vector3f Camera::getLookAtPoint(void) { return (position + lookAtVector); }


/**
* Get the up vector point of the camera
*
* @return
*     Camera up vector point as a Vector3f
*/
//Vector3f Camera::getUpVector(void) { return (upVector); }


/**
 * Get the view matrix of the camera
 *
 * @return
 *   camera view matrix
 */
Matrix4f Camera::getViewMatrix(Matrix4f *viewMatrix) {
    //need to recompute each time?
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
    if(viewMatrix != NULL) *viewMatrix = viewMat;
    return viewMat;
}



/******************************************************************/

/**
* Translate the camera's position
*
* @params
*   dx  translation in the x direction
*   dy  translation in the y direction
*   dz  translation in the z direction
*/
void Camera::translate(float dx, float dy, float dz) {
	//update the position
    position.x += dx;
    position.y += dy;
    position.z += dz;
    
    //update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
}


/**
* Change the camera's position relative to its current position
*
* @params
*   dv  vector3f specifying x y & z translation
*/
void Camera::translate(Vector3f dv) {
    position.x += dv.x;
    position.y += dv.y;
    position.z += dv.z;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
}

/**
* Set the camera's position to a specific position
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
    
    //update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
}

/**
* Move the camera to a specific position
*
* @params
*   dv  vector specifying x y & z position
*/
void Camera::setPosition(Vector3f dv) {
    position.x = dv.x;
    position.y = dv.y;
    position.z = dv.z;
    
    //update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
}


/******************************************************************/
/**
* Move the camera forwards/along the look at vector
*
* @params
*   units   how far forwards to move
* @return
*   camera's new position
*/
Vector3f Camera::moveForward(float units) {
    //update the position using the lookAtVector
    position += lookAtVector * units;

    //update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
    return position;
}


/**
 * Move the camera backwards/along the look at vector
 *
 * @params
 *   units  how far backwards to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveBackward(float units) {
     return moveForward(-units);
}





/*********************************************************************************/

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
    
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
}


/*********************************************************************************/
/**
 * Update the camera speed (number of units to move each cycle)
 *
 * @params
 *   speed  how much to increase the current speed
 */
void Camera::updateSpeed(float speed) { this->speed += speed; }


/**
 * Get the current camera speed
 *
 * @returns
 *   the current camera speed
 */
float Camera::getSpeed(void) { return speed; }


/*********************************************************************************/


/**
 * Set the camera look at vector
 *
 * @params
 *   x - new lookAt x position
 *   y - new lookAt y position
 *   z - new lookAt z position
 *//*
int Camera::changeLookAtVector(float x, float y, float z)
{
	lookAtVector.x = x;
	lookAtVector.y = y;
	lookAtVector.z = z;
	// update the view matrix
	viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);

	return 0;
}*/



/*********************************************************************************/


/**
 * Move the camera right
 *
 * @params
 *   units   how far right to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveRight(float units) {
     position.x += units;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);

    return position;
}


/**
 * Move the camera left
 *
 * @params
 *   units  how far left to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveLeft(float units) {
	return moveRight(-units);
}


/****************************************************************************************/
// zoom functions


/**
 * Zoom the camera in once
 */
void Camera::zoomIn() { zoomIn(1); }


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
 * Zoom the camera out once by changing the field of view
 */
void Camera::zoomOut() { zoomOut(1); }

/**
 * Zoom the camera out by changing the field of view
 *
 * @params
 *   units   how much to zoom the camera
 */
void Camera::zoomOut(float units) { zoomIn(-units); }




/**
 * Set the perspective projection of the camera
 *
 * @params
 *   fieldOfView -
 *   aspectRatio -
 *   nearPlane   -
 *   farPlane    -
 * @return
 *   0?
 *//*
int Camera::setPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane) {
	this->fieldOfView = fieldOfView;
	this->aspectRatio = aspectRatio;
	this->nearPlane = nearPlane;
	this->farPlane = farPlane;
	projMat = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);

	return 0;
}*/


/**
 * Get the projection matrix of the camera
 *
 * @params
 *   projMatrix -
 * @return
 *   the projection transformation matrix
 */
Matrix4f Camera::getProjectionMatrix(Matrix4f *projMatrix) {
	if(projMatrix != NULL) *projMatrix = projMat;

	return projMat;
}
