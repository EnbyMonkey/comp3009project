#include "Model.h"

Model::Model() {}

Model::~Model() {}

/**
* Initialize vertex array and index buffer
*
* @params
*   attribs  map containing
*/
void Model::initBuffers(std::map<std::string, unsigned int> attribs) {
    unsigned int vertexPositionLocation = attribs["vtxPos"]; //could define these strings somewhere maybe?
    unsigned int vertexColourLocation = attribs["vtxColour"];
    //unsigned int vertexNormalLocation = attribLocations["normal"];
    
    //set vao
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    
    //fill vertices buffer
    glGenBuffers(1, &vtxVBO);
    glBindBuffer(GL_ARRAY_BUFFER, vtxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * this->vertices.size(), (void *) this->vertices.data(), GL_STATIC_DRAW);
    
    //fill indices buffer
    glGenBuffers(1, &indVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indVBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) *  this->indices.size(), (void *) this->indices.data(), GL_STATIC_DRAW);
    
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
}


struct material Model::getMaterial() {
    return material;
}

/**
* Render the model using triangles via indicies
*/
void Model::render() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, (int) indices.size(), GL_UNSIGNED_INT, NULL);
    glBindVertexArray(0);
}


/**
* Get the model matrix
*
* @return
*   The model's current location matrix
*/
glm::mat4 Model::getModelMat() {
    return modelMat;
}
