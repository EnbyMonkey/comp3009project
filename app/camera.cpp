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
    Vector4f u;
    Vector3f rotVector(0.0,0.0,0.0);
    rotVector = -lookAtVector;

    // create rotation matrix
    rotMat = Matrix4f::rotateVector(rotVector, degrees, 1);
    
    // rotate the camera
    u = rotMat * upVector;
    upVector = u.to3D();
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
}


/**
 * Perform a pitch rotation
 *
 * @params
 *     degrees  the number of degrees to rotate
 */
void Camera::pitch(float degrees) {
    Vector3f rotVector(0.0,0.0,0.0);
    Vector4f u;

    // get rotation axis
    rotVector = Vector3f::cross(lookAtVector, upVector);

    // create rotation matrix
    rotMat = Matrix4f::rotateVector(rotVector, degrees, 1);

    // rotate the up vector)
    u = rotMat * upVector;
    upVector = u.to3D();

    // rotate the lookAtVector
    u = rotMat * lookAtVector;
    lookAtVector = u.to3D();

    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
}

/**
* Perform a yaw rotation
*
* @params
*     degrees  the number of degrees to rotate
*/
void Camera::yaw(float degrees) {
    Vector4f u;
    Vector3f rotVector(0.0,0.0,0.0);
    rotVector = upVector;

    // create rotation matrix around the upvector
    rotMat = Matrix4f::rotateVector(rotVector, degrees, 1);
    
    // rotate the lookAtVector
    u = rotMat * lookAtVector;
    lookAtVector = u.to3D();

    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);
}

/**
 * Perform a rotation by updating the camera's up vector
 *
 * @params
 *  rotVector -
 *  angleRad  -
 * @return
 *   success/fail
 */
int Camera::updateOrientation(Vector3f rotVector, float angleRad) {
    Vector3f xaxis(0.0,0.0,0.0);
    Vector4f u;

    // create rotation matrix
    rotMat = Matrix4f::rotateVector(rotVector, angleRad, 0);
    // rotate the camera (up vector and/or looAtVector)
    u = rotMat*upVector;
    upVector = u.to3D();
    u = rotMat*lookAtVector;
    lookAtVector = u.to3D();

    // update the upVector
    xaxis = Vector3f::cross(upVector, lookAtVector);
    upVector = Vector3f::cross(lookAtVector, xaxis);
    upVector.normalize();
    lookAtVector.normalize();
    return 0;
}


/******************************************************************/
/**
* Get the current position of the camera
*
* @return
*     Camera position as a Vector3f
*/
Vector3f Camera::getPosition(void) { return (position); }


/**
* Get the lookAt point of the camera
*
* @return
*     Camera lookAt point as a Vector3f
*/
Vector3f Camera::getLookAtPoint(void) { return (position + lookAtVector); }


/**
* Get the up vector point of the camera
*
* @return
*     Camera up vector point as a Vector3f
*/
Vector3f Camera::getUpVector(void) { return (upVector); }


/**
 * Get the view matrix of the camera
 *
 * @return
 *   Camera transformation matrix
 */
Matrix4f Camera::getViewMatrix(Matrix4f *viewMatrix)
{
    Vector3f lookAtPoint;
    Matrix4f m;

    lookAtPoint = position+lookAtVector;
    m = Matrix4f::cameraMatrix(position, lookAtPoint, upVector);
    if (viewMatrix != NULL) *viewMatrix = m;

    return(m);
}



/******************************************************************/

/**
* Change the camera's position relative to its current position
*
* @params
*   dx - translation in the x direction
*   dy - translation in the y direction
*   dz - translation in the z direction
* @return
*   1: if failed
*   0: if successful
*/
int Camera::changePositionDelta(float dx, float dy, float dz) {
	//update the position
    position.x += dx;
    position.y += dy;
    position.z += dz;
    
    //update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
    
    return 0;
}


/**
* Change the camera's position relative to its current position
*
* @params
*   dv - vector3f specifying x y & z translation
* @return
*   1: if failed
*   0: if successful
*/
int Camera::changePositionDelta(Vector3f *dv) {
    position.x += dv->x;
    position.y += dv->y;
    position.z += dv->z;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);

    return 0;
}

/**
* Set the camera's position to a specific position
*
* @params
*   dx - new x position
*   dy - new y position
*   dz - new z position
* @return
*   1: if failed
*   0: if successful
*/
int Camera::changeAbsPosition(float x, float y, float z) {
    position.x = x;
    position.y = y;
    position.z = z;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);
    
    return 0;
}

/**
* Set the camera's position to a specific position
*
* @params
*   dv - vector3f specifying x y & z position
* @return
*   1: if failed
*   0: if successful
*/
int Camera::changeAbsPosition(Vector3f *v) {
    position.x = v->x;
    position.y = v->y;
    position.z = v->z;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);

    return 0;
}


/******************************************************************/
/**
* Move the camera forwards/along the look at vector
*
* @params
*   numUnits - how far forwards to move
* @return
*   camera's new position
*/
Vector3f Camera::moveForward(float numUnits) {
    //  update the position using the lookAtVector
    position += lookAtVector * numUnits;

    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, lookAtVector, upVector);

    return (position);
}


/**
 * Move the camera backwards/along the look at vector
 *
 * @params
 *   numUnits - how far backwards to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveBackward(float numUnits) {
     return(moveForward(-numUnits));
}





/*********************************************************************************/


/**
 * Set the camera's initial position parameters
 *
 * @params
 *   position    - camera position
 *   lookAtPoint - point the camera is looking at
 *   upVector    - camera up vector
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
 *   speed - how much to increase the current speed
 */
void Camera::updateSpeed(float speed) {
	this->speed += speed;
}


/**
 * Get the current camera speed
 *
 * @returns
 *   the current camera speed
 */
float Camera::getSpeed(void) { return(speed); }


/*********************************************************************************/


/**
 * Set the camera look at vector
 *
 * @params
 *   x - new lookAt x position
 *   y - new lookAt y position
 *   z - new lookAt z position
 */
int Camera::changeLookAtVector(float x, float y, float z)
{
	lookAtVector.x = x;
	lookAtVector.y = y;
	lookAtVector.z = z;
	// update the view matrix
	viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);

	return 0;
}



/*********************************************************************************/


/**
 * Move the camera right
 *
 * @params
 *   numUnits - how far right to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveRight(float numUnits) {
    // compute the the moving direction
    Vector3f moveVector;

    // move vector is a cross product
    moveVector = Vector3f::cross(upVector, lookAtVector);
    moveVector.normalize();


    // update the position along the vector
    position.x += numUnits;
    
    // update the view matrix
    viewMat = Matrix4f::cameraMatrix(position, position + lookAtVector, upVector);

    return (position);
}


/**
 * Move the camera left
 *
 * @params
 *   numUnits - how far left to move
 * @return
 *   camera's new position
 */
Vector3f Camera::moveLeft(float numUnits) {
	return(moveRight(-numUnits));
}


/****************************************************************************************/
// zoom functions


/**
 * Zoom the camera in once by changing the field of view
 *
 * @return
 *   0?
 */
void Camera::zoomIn() { zoomIn(1); }


/**
 * Zoom the camera in by changing the field of view
 *
 * @params
 *   zoom - how much to zoom the camera
 */
void Camera::zoomIn(float zoom) {
    // update the size of the field of view
    fieldOfView -= zoom;

    // make sure that the field of view is not too small
    if(fieldOfView < 10) fieldOfView = 10;

    // update the projection matrix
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
 *   zoom   how much to zoom the camera
 */
void Camera::zoomOut(float zoom) { zoomIn(-zoom); }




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
 */
int Camera::setPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane) {
	this->fieldOfView = fieldOfView;
	this->aspectRatio = aspectRatio;
	this->nearPlane = nearPlane;
	this->farPlane = farPlane;
	projMat = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);

	return 0;
}


/**
 * Get the projection matrix of the camera
 *
 * @params
 *   projMatrix -
 * @return
 *   the projection transformation matrix
 */
Matrix4f Camera::getProjectionMatrix(Matrix4f *projMatrix) {
	Matrix4f m;

	m = Matrix4f::symmetricPerspectiveProjectionMatrix(fieldOfView, aspectRatio, nearPlane, farPlane);
	if (projMatrix != NULL) *projMatrix = m;

	return(m);
}
