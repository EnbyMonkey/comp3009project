#pragma once
#include "GL/nuss_matrix.h"

class Camera
{
public:
	Camera();
	~Camera();
    
    void setCamera(Vector3f position, Vector3f lookAtPoint, Vector3f upVector);
    
	void roll(float degrees);
    void pitch(float degrees);
    void yaw(float degrees);
    
	Vector3f getPosition();
	Vector3f getLookAtPoint();
	Vector3f getUpVector();
    Matrix4f getViewMatrix(Matrix4f * viewMatrix);
    Matrix4f getProjectionMatrix(Matrix4f *projMatrix);
	float getSpeed();

    int setPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane);
    int changeLookAtVector(float x, float y, float z);
    void updateSpeed(float speed);
    
	int changePositionDelta(float dx, float dy, float dz);
	int changePositionDelta(Vector3f *dv);
	int changeAbsPosition(float x, float y, float z);
	int changeAbsPosition(Vector3f *v);
	int changeAbsPosition(Vector3f v);
    
	Vector3f moveForward(float numUnits);
	Vector3f moveBackward(float numUnits);
	Vector3f moveRight(float numUnits);
	Vector3f moveLeft(float numUnits);
    
	void zoomIn(void);
    void zoomIn(float zoom);
    void zoomOut(void);
    void zoomOut(float zoom);


private:
	Matrix4f viewMat;
	Matrix4f projMat;
	Matrix4f rotMat;
	Vector3f position;
	Vector3f upVector;
	Vector3f lookAtVector;
	float speed;

	//perspective projection fields
	float fieldOfView;
	float aspectRatio;
	float nearPlane;
	float farPlane;
    
    void updateViewMatrix();
    int updateOrientation(Vector3f rotVector, float angleRad);
};
