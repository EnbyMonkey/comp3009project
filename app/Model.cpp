#include "Model.h"

// tiny obj loader: https://github.com/tinyobjloader/tinyobjloader
#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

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
* Load a .obj file using tinyobj_loader
*/
void Model::loadObj(std::string filePath, ColourList colours) {
    std::string inputfile = filePath;
    tinyobj::ObjReaderConfig reader_config;

    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(inputfile, reader_config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader: " << reader.Error();
        }
        std::cout << "Error reading " << filePath << std::endl;
        exit(1);
    }

    if (!reader.Warning().empty()) {
        std::cout << "TinyObjReader: " << reader.Warning();
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();
    
    int vtxNum = (int)attrib.vertices.size();/*
    for(int i = 0; i < vtxNum; i+=3) {
        tinyobj::real_t vx = attrib.vertices[i + 0];
        tinyobj::real_t vy = attrib.vertices[i + 1];
        tinyobj::real_t vz = attrib.vertices[i + 2];
        
        tinyobj::real_t nx = attrib.normals[i + 0];
        tinyobj::real_t ny = attrib.normals[i + 1];
        tinyobj::real_t nz = attrib.normals[i + 2];
        
        tinyobj::real_t tx = attrib.texcoords[i + 0];
        tinyobj::real_t ty = attrib.texcoords[i + 1];
        
        tinyobj::real_t red = attrib.colors[i + 0];
        tinyobj::real_t green = attrib.colors[i + 1];
        tinyobj::real_t blue  = attrib.colors[i + 2];
        
        Vertex vertex = { { vx, vy, vz, 1 }, {red, green, blue, 1}, {nx, ny, nz}, {tx, ty} };
        vertices.push_back(vertex);
    }*/
    vertices.resize(vtxNum);
    
    // Loop over shapes
    for (size_t s = 0; s < shapes.size(); s++) {
        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            size_t fv = size_t(shapes[s].mesh.num_face_vertices[f]);

            // Loop over vertices in the face.
            for (size_t v = 0; v < fv; v++) {
                // access to vertex
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                int vtxIndex = idx.vertex_index;
                indices.push_back(vtxIndex);
                
                tinyobj::real_t vx = attrib.vertices[3*size_t(idx.vertex_index)+0];
                tinyobj::real_t vy = attrib.vertices[3*size_t(idx.vertex_index)+1];
                tinyobj::real_t vz = attrib.vertices[3*size_t(idx.vertex_index)+2];
                
                tinyobj::real_t nx = attrib.normals[3*size_t(idx.normal_index)+0];
                tinyobj::real_t ny = attrib.normals[3*size_t(idx.normal_index)+1];
                tinyobj::real_t nz = attrib.normals[3*size_t(idx.normal_index)+2];
                
                tinyobj::real_t tx = attrib.texcoords[2*size_t(idx.texcoord_index)+0];
                tinyobj::real_t ty = attrib.texcoords[2*size_t(idx.texcoord_index)+1];
                
                /*tinyobj::real_t red = attrib.colors[3*size_t(idx.vertex_index)+0];
                tinyobj::real_t green = attrib.colors[3*size_t(idx.vertex_index)+1];
                tinyobj::real_t blue  = attrib.colors[3*size_t(idx.vertex_index)+2];*/
                
                vertices[vtxIndex] = { { vx, vy, vz, 1 }, colours[s], {nx, ny, nz}, {tx, ty} };
                
                //set colour according to shape
                //vertices[vtxIndex].colour = colours[s];
            }
            index_offset += fv;
        }
    }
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
