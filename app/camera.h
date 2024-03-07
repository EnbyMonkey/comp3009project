#pragma once
#include "defs.h"
#include "GL/nuss_matrix.h"

class Camera
{
public:
	Camera();
	~Camera();
    
   
    Vector3f getPosition();
    Matrix4f getViewMatrix(Matrix4f *viewMatrix);
    Matrix4f getProjectionMatrix(Matrix4f *projMatrix);
    
    
    void setCamera(Vector3f position, Vector3f lookAtPoint, Vector3f upVector);
    void setLookAtPoint(float x, float y, float z);
    void setPosition(float x, float y, float z);
    void setPosition(Vector3f dv);
    
    
    void rotate(int dir, float degrees);
    void translate(float x, float y, float z);
    void translate(Vector3f dv);
    void move(int dir, float units = 1);
    void zoomIn(float units = 1);
    void zoomOut(float units = 1);


private:
	Matrix4f viewMat;
	Vector3f position;
	Vector3f upVector;
	Vector3f lookAtVector;

	//perspective projection fields
    Matrix4f projMat;
	float fieldOfView;
	float aspectRatio;
	float nearPlane;
	float farPlane;
    
    float moveSpeed;
    float rotateSpeed;
    
    void updateViewMat();
};
