#include "PalmTree.h"

PalmTree::PalmTree() {
    ColourList colours;
    colours.push_back(glm::vec4(0.559, 0.414, 0.28, 1)); //bark colour
    colours.push_back(glm::vec4(0.367, 0.72, 0.398, 1)); //leaf colour
    
    loadObj("Free_Palm.obj", colours);


    // set material
    material.ambient = 1;
    material.diffuse = 1;
    material.specular = 0.2;
    material.radiation = 0.5;


    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    scaleMat = glm::scale(scaleMat, glm::vec3(20, 20, 20));
    glm::mat4 translationMat = glm::mat4(1);
    translationMat = glm::translate(translationMat, glm::vec3(0, -50, 0));
    modelMat = translationMat * scaleMat * modelMat;
}

PalmTree::~PalmTree() {};

void PalmTree::render() { Model::render(); }
