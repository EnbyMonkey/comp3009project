#include "PalmTree.h"

PalmTree::PalmTree() {
    loadObj("free_palm.obj");


    // set material
    material.ambient = 1;
    material.diffuse = 1;
    material.specular = 0.2;
    material.radiation = 0.5;


    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    scaleMat = glm::scale(scaleMat, glm::vec3(1024, 1, 1024));
    glm::mat4 translationMat = glm::mat4(1);
    translationMat = glm::translate(translationMat, glm::vec3(0, -25, 0));
    modelMat = translationMat * scaleMat * modelMat;
}

PalmTree::~PalmTree() {};

void PalmTree::render() { Model::render(); }
