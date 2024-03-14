#include "Cube.h"

Cube::Cube() {}
Cube::~Cube() {}

Cube::Cube(std::map<std::string, GLuint> attribs) {
	unsigned int vertexPositionLocation = attribs["vtxPos"];
	unsigned int vertexColourLocation = attribs["vtxColour"];
	//unsigned int vertexNormalLocation = attribLocations["normal"];
    
    //define these somewhere? standard for cube
    int vtxNum = 8;
    int indexNum = 36;
    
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
    for (int i = 0; i < vtxNum; i++) {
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
    for (int i = 0; i < indexNum; i++) {
        this->indices.push_back(indices[i]);
    }

    //feel like this part is the same for all models. move to parent?
    //set vao
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    
    //fill vertices buffer
    glGenBuffers(1, &vtxVBO);
    glBindBuffer(GL_ARRAY_BUFFER, vtxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vtxNum, (void *) this->vertices.data(), GL_STATIC_DRAW);
    
    //fill indices buffer
    glGenBuffers(1, &indVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indVBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * indexNum, (void *) this->indices.data(), GL_STATIC_DRAW);
    
    //link vertex position
    glEnableVertexAttribArray(vertexPositionLocation);
    glVertexAttribPointer(vertexPositionLocation, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    
    //link vertex colour
    glEnableVertexAttribArray(vertexColourLocation);
    glVertexAttribPointer(vertexColourLocation, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, colour));
    
    //link vertex normals
    /*glEnableVertexAttribArray(vertexNormalLocation);
     glVertexAttribPointer(vertexNormalLocation, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));*/
    
    //release
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    checkError();
    
    
    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    modelMat = glm::scale(scaleMat, glm::vec3(10, 10, 10)) * modelMat;
}

void Cube::render() {
	glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indVBO);
    glDrawElements(GL_TRIANGLES, (int) indices.size(), GL_UNSIGNED_INT, NULL);
    
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
