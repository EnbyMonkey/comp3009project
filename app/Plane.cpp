#include "Plane.h"

Plane::Plane() {};
Plane::~Plane() {};

Plane::Plane(std::map<std::string, unsigned int> attribs) {
    // set vertex info
                            // position     color
    Vertex vertices[] = { {{ 1, 0,  1, 1}, {0.5, 0.5, 0.5, 1}},
                          {{ 1, 0, -1, 1}, {0.5, 0.5, 0.5, 1}},
                          {{-1, 0, -1, 1}, {0.5, 0.5, 0.5, 1}},
                          {{-1, 0,  1, 1}, {0.5, 0.5, 0.5, 1}}};


    for (int i = 0; i < std::size(vertices); i++) {
        this->vertices.push_back(vertices[i]);
    }


    //create index info
    int indices[] = { 0, 1, 2, 3, 0, 2 };

    for (int i = 0; i < std::size(indices); i++) {
        this->indices.push_back(indices[i]);
    }
    
    // the plane is in the x-z plane, so the normal is [0, 1, 0]
    glm::vec3 normal = glm::vec3(0, 1, 0);

    for (int i = 0; i < this->vertices.size(); ++i) {
        this->vertices[i].normal = normal;
    }


    // set material
    material.ambient = 0.2;
    material.diffuse = 0.75;
    material.specular = 0.8;
    material.radiation = 0.5;

    //send the vertex & index info to buffers
    initBuffers(attribs);

    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    scaleMat = glm::scale(scaleMat, glm::vec3(1024, 1, 1024));
    glm::mat4 translationMat = glm::mat4(1);
    translationMat = glm::translate(translationMat, glm::vec3(0, -25, 0));
    modelMat = translationMat * scaleMat * modelMat;
}


void Plane::render() { Model::render(); }
