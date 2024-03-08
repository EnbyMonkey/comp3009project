#include "Model.h"

Model::Model() {}

Model::Model(glm::vec3* v, glm::vec3* c) {
	vertices = v;
	colors = c;
}

Model::~Model() {};

int Model::render() {}

void Model::setInitialOrientation(glm::vec3 orientation) {
	this->orientation = orientation;
}

void Model::setInitialOrientation(float angleX, float angleY, float angleZ) {
	orientation = glm::vec3(angleX, angleY, angleZ);
}

void Model::setInitialPosition(glm::vec3 position) {
	this->position = position;
}

void Model::setInitialPosition(int posX, int posY, int posZ) {
	this->position = glm::vec3(posX, posY, posZ);
}

/*
void Model::rotate(float angleX, float angleY, float angleZ) {

}
*/
