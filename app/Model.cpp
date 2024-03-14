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
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indVBO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, NULL); //use vertex size
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

// move implementation to child
// move to constructor
void Model::initGeom() {
    int vtxNum = 8;
    int indexNum = vtxNum * vtxNum;
    //TEMP until child
    GLuint positionLoc = 0;
    GLuint colourLoc = 1;
    
    //set vertex info
    
    //                     position         colour                  normal here later
    Vertex vertices[] = {{{-1, -1, -1, 1}, {0.25, 0.25, 0.25, 1}},
                         {{ 1, -1, -1, 1}, {0.75, 0.75, 0.75, 1}},
                         {{ 1, -1,  1, 1}, {0.25, 0.25, 0.25, 1}},
                         {{-1, -1,  1, 1}, {0.75, 0.75, 0.75, 1}},
                         {{-1,  1, -1, 1}, {0.25, 0.25, 0.25, 1}},
                         {{ 1,  1, -1, 1}, {0.75, 0.75, 0.75, 1}},
                         {{ 1,  1,  1, 1}, {0.25, 0.25, 0.25, 1}},
                         {{-1,  1,  1, 1}, {0.75, 0.75, 0.75, 1}}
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

    //set vao
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    
    //fill indices buffer
    glGenBuffers(1, &indVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indVBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(this->indices), (void *) this->indices.data(), GL_STATIC_DRAW);
    
    //fill vertex buffer
    glGenBuffers(1, &vtxVBO);
    glBindBuffer(GL_ARRAY_BUFFER, vtxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(this->vertices), (void *) this->vertices.data(), GL_STATIC_DRAW);
    
    //link vertex position
    glEnableVertexAttribArray(positionLoc);
    glVertexAttribPointer(positionLoc, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    
    //link vertex colour
    glEnableVertexAttribArray(colourLoc);
    glVertexAttribPointer(colourLoc, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, colour));
    
    //disable
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    
    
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
