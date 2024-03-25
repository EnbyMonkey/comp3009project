#include "Cube.h"

Cube::Cube() {}
Cube::~Cube() {}

Cube::Cube(std::map<std::string, GLuint> attribs) {
    //set vertex info
    //                    position         colour                  normal later
    Vertex vertices[] = {{{-1, -1, -1, 1}, {0.25, 0.25, 0.75, 1}},
                         {{ 1, -1, -1, 1}, {0.25, 0.75, 0.75, 1}},
                         {{ 1, -1,  1, 1}, {0.75, 0.25, 0.75, 1}},
                         {{-1, -1,  1, 1}, {0.75, 0.75, 0.25, 1}},
                         {{-1,  1, -1, 1}, {0.75, 0.25, 0.55, 1}},
                         {{ 1,  1, -1, 1}, {0.05, 0.85, 0.25, 1}},
                         {{ 1,  1,  1, 1}, {0.05, 0.25, 0.85, 1}},
                         {{-1,  1,  1, 1}, {0.05, 1.00, 1.00, 1}}
     };
    for (int i = 0; i < std::size(vertices); i++) {
        this->vertices.push_back(vertices[i]);
    }
    
    //create index info
    int indices[] = {
        // front face
        0, 1, 4,
        1, 5, 4,
        // top face
        4, 5, 6,
        6, 7, 4,
        // back face
        2, 6, 7,
        3, 2, 7,
        // bottom face
        0, 2, 1,
        2, 0, 3,
        // left face
        0, 4, 7,
        0, 7, 3,
        // right face
        1, 2, 5,
        2, 6, 5
    };
    for (int i = 0; i < std::size(indices); i++) {
        this->indices.push_back(indices[i]);
    }
    
    //set material
    material.ambient = glm::vec3(0.2, 0.2, 0.2);
    material.diffuse = glm::vec3(0.75, 0.75,  0.75);
    material.specular = glm::vec3(0.8, 0.8, 0.8);
    material.radiation = glm::vec3(0.5, 0.5, 0.5);
    
    //send the vertex & index info to buffers
    initBuffers(attribs);
    
    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    modelMat = glm::scale(scaleMat, glm::vec3(10, 10, 10)) * modelMat;
}

void Cube::render() { Model::render(); }
