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
	//Vector3f getLookAtPoint();
	//Vector3f getUpVector();
    Matrix4f getViewMatrix(Matrix4f *viewMatrix);
    Matrix4f getProjectionMatrix(Matrix4f *projMatrix);
	float getSpeed();

    //int setPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane);
    //int changeLookAtVector(float x, float y, float z);
    void updateSpeed(float speed);
    
    void translate(float x, float y, float z);
    void translate(Vector3f dv);
    void setPosition(float x, float y, float z);
    void setPosition(Vector3f dv);
    
	Vector3f moveForward(float units);
	Vector3f moveBackward(float units);
	Vector3f moveRight(float units);
	Vector3f moveLeft(float units);
    
	void zoomIn();
    void zoomIn(float units);
    void zoomOut();
    void zoomOut(float units);


private:
	Matrix4f viewMat;
	//Matrix4f rotMat;
	Vector3f position;
	Vector3f upVector;
	Vector3f lookAtVector;

	//perspective projection fields
    Matrix4f projMat; //perspective projecyion
	float fieldOfView;
	float aspectRatio;
	float nearPlane;
	float farPlane;
    
    float speed;
    
    void updateViewMatrix();
    void updateOrientation(Vector3f rotVector, float angleRad);
};
