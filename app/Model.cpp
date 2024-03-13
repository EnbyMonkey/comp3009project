#include "Model.h"

/*
Model::Model(std::string vertexShaderFilePath,
	std::string fragmentShaderFilePath, 
	std::vector<glm::vec3> vertices, 
	std::vector<glm::vec2> uvs,
	std::vector<glm::vec3> normals,
	std::vector<unsigned short> indices,
	std::vector<glm::vec3> indexed_vertices,
	std::vector<glm::vec2> indexed_uvs,
	std::vector<glm::vec3> indexed_normals) :
shader(vertexShaderFilePath, fragmentShaderFilePath),
vertices(vertices),
uvs(uvs),
normals(normals),
indices(indices),
indexed_vertices(indexed_vertices),
indexed_uvs(indexed_uvs),
indexed_normals(indexed_normals)
{}
*/


//pass in locations of attributes in shader
Model::Model() {}

Model::~Model() {}

// move implementation to child
void Model::render() {
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36); //use vertex size
    glBindVertexArray(0);
}

// move implementation to child
// move to constructor
void Model::initGeom() {
    //set vertex info
    
    //                     position         colour                  normal here later
    Vertex vertices[8] = {{{-1, -1, -1, 1}, {0.25, 0.25, 0.25, 1}},
                          {{ 1, -1, -1, 1}, {0.75, 0.75, 0.75, 1}},
                          {{ 1, -1,  1, 1}, {0.25, 0.25, 0.25, 1}},
                          {{-1, -1,  1, 1}, {0.75, 0.75, 0.75, 1}},
                          {{-1,  1, -1, 1}, {0.25, 0.25, 0.25, 1}},
                          {{ 1,  1, -1, 1}, {0.75, 0.75, 0.75, 1}},
                          {{ 1,  1,  1, 1}, {0.25, 0.25, 0.25, 1}},
                          {{-1,  1,  1, 1}, {0.75, 0.75, 0.75, 1}}
     };
    for (int i = 0; i < 8; i++) {
        this->vertices.push_back(vertices[i]);
    }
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
    for (int i = 0; i < 36; i++) {
        this->indices.push_back(indices[i]);
    }

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    // fill buffer
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // link vertex attributes
    glBindVertexArray(cubeVAO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    // glVertexAttribPointer(positionLoc, 4, GL_FLOAT, GL_FALSE, sizeof(myVertex), (void*)offsetof(myVertex, v));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    modelMat = glm::scale(scaleMat, glm::vec3(10, 10, 10)) * modelMat;
}

/*
void Model::initGeom(std::string vertex_shader, std::string fragment_shader) {
	
}
*/

glm::mat4 Model::getModelMat() {
    return modelMat;
}
