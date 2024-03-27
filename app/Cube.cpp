#include "Cube.h"

Cube::Cube() {}
Cube::~Cube() {}

Cube::Cube(std::map<std::string, GLuint> attribs) {
    //set vertex info
    //                    position         colour
    Vertex vertices[] = {{{-1, -1,  1, 1}, {0.25, 0.25, 0.75, 1}},
                         {{ 1, -1,  1, 1}, {0.25, 0.75, 0.75, 1}},
                         {{ 1,  1,  1, 1}, {0.75, 0.25, 0.75, 1}},
                         {{-1,  1,  1, 1}, {0.75, 0.75, 0.25, 1}},
                         {{-1, -1, -1, 1}, {0.75, 0.25, 0.55, 1}},
                         {{ 1, -1, -1, 1}, {0.05, 0.85, 0.25, 1}},
                         {{ 1,  1, -1, 1}, {0.05, 0.25, 0.85, 1}},
                         {{-1,  1, -1, 1}, {0.05, 1.00, 1.00, 1}}
     };
    for (int i = 0; i < std::size(vertices); i++) {
        this->vertices.push_back(vertices[i]);
    }
    
    //create index info
    int indices[] = {
        // front face
        0, 1, 2,
        2, 3, 0,
        // top face
        3, 2, 6,
        6, 7, 3,
        // back face
        7, 6, 5,
        5, 4, 7,
        // bottom face
        4, 5, 1,
        1, 0, 4,
        // left face
        4, 0, 3,
        3, 7, 4,
        // right face
        1, 5, 6,
        6, 2, 1
    };
    for (int i = 0; i < std::size(indices); i++) {
        this->indices.push_back(indices[i]);
    }
    
    
    /* calculate normal for the first triangle of each face
       and add it to the adjacent vertices' normals */
    for(int i = 0; i < this->indices.size(); i += 6) {
        Vertex* v[3];
        
        for(int j = 0; j < 3; j++) {
            v[j] = &this->vertices[indices[i + j]];
        }
        
        //get two edges of triangle to cross product
        glm::vec4 e1 = v[1]->pos - v[0]->pos;
        glm::vec4 e2 = v[2]->pos - v[1]->pos;
        
        glm::vec3 norm = glm::cross(glm::vec3(e1), glm::vec3(e2));
        norm = glm::normalize(norm);
        
        //add face normal to relavent vertices
        for(int j = 0; j < 3; j++) { v[j]->normal += norm; }
    }
    

    //set material
    material.ambient = glm::vec3(0.2, 0.2, 0.2);
    material.diffuse = glm::vec3(0.75, 0.75, 0.75);
    material.specular = glm::vec3(0.8, 0.8, 0.8);
    material.radiation = glm::vec3(0.5, 0.5, 0.5);
    
    //send the vertex & index info to buffers
    initBuffers(attribs);
    
    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    modelMat = glm::scale(scaleMat, glm::vec3(20, 20, 20)) * modelMat;
}

void Cube::render() { Model::render(); }
