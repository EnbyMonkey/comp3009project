#include "Model.h"

Model::Model() {}

Model::~Model() {}

/**
 * Initialize vertex array and index buffer
 */
void Model::initBuffers() {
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
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    
    //link vertex colour
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, colour));
    
    //link vertex normals
    glEnableVertexAttribArray(2);
     glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    
    //link vertex uvs
    glEnableVertexAttribArray(3);
     glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    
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


void Model::setTexture(Texture *texture, int repeats) {
    checkError();
    this->texture = texture;
    
    //set number of texture repeats
    if(repeats > 1) {
        for (int i = 0; i < this->vertices.size(); i++) {
            this->vertices[i].uv *= repeats;
        }
    }
}


/**
 * Render the model using triangles via indicies
 */
void Model::render() {
    texture->bind(MODEL_TEX_LOC);
    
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
