#include "Cube.h"

Cube::Cube() {}
Cube::~Cube() {}

Cube::Cube(std::map<std::string, GLuint> attribs) {
    //set vertex info
    //                    position         colour
    /*Vertex vertices[] = {{{-1, -1,  1, 1}, {1, 0.8, 0, 1}},
                         {{ 1, -1,  1, 1}, {1, 0.8, 0, 1}},
                         {{ 1,  1,  1, 1}, {1, 0.8, 0, 1}},
                         {{-1,  1,  1, 1}, {1, 0.8, 0, 1}},
                         {{-1, -1, -1, 1}, {1, 0.8, 0, 1}},
                         {{ 1, -1, -1, 1}, {1, 0.8, 0, 1}},
                         {{ 1,  1, -1, 1}, {1, 0.8, 0, 1}},
                         {{-1,  1, -1, 1}, {1, 0.8, 0, 1}}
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
       and add it to the adjacent vertices' normals *//*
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
    }*/
    
    int i, j, k;
    int numRows;
    int numCols;
    int numVtx;
    int numTriangles;
    glm::vec4 pos;
    glm::vec4 col;
    float alpha;
    float beta;
    float deltaAlpha;
    float deltaBeta;
    int numLong = 40, numLat = 40;

    numRows = numLat * 2;  // number of horizonal slabs
    numCols = numLong;    // number of vertical slabs

    numVtx = (numRows + 1) * (numCols + 1);
    this->vertices.resize(0);


    numTriangles = numRows * numCols * 2;
    this->indices.resize(0);

    // Fill the vertex buffer with positions
    k = 0;
    alpha = 0.0f;  // angle of latitude starting from the "south pole"
    deltaAlpha = (float)90.0 / numLat; // increment of alpha
    beta = 0;   // angle of the longtidute
    deltaBeta = (float)360.0 / (numLong);    // increment of beta

    for (i = 0, alpha = -90; i <= numRows; i++, alpha += deltaAlpha) {
        for (j = 0, beta = 0; j <= numCols; j++, beta += deltaBeta) {
            pos.x = cos(glm::radians(alpha))*cos(glm::radians(beta));
            pos.z = cos(glm::radians(alpha))*sin(glm::radians(beta));
            pos.y = sin(glm::radians(alpha));
            pos.w = 1.0;

            col = pos;
            col.x = fabs(col.x); col.y = fabs(col.y); col.z = fabs(col.z);
            col.x = 1; col.y = 0.0; col.z = 0;
            //vtx[k] = Vertex(pos, pos);
            this->vertices.push_back(Vertex(pos, glm::vec3(pos.x, pos.y, pos.z), col));

        }
    }




    // fill the index buffer

    k = 0;
    for (i = 0; i < numRows; i++) {
        for (j = 0; j < numCols; j++) {
            // fill indices for the quad
            // change by making a quad function
            this->indices.push_back(i * (numCols + 1) + j);
            this->indices.push_back(i * (numCols + 1) + j + 1);
            this->indices.push_back((i + 1) * (numCols + 1) + j + 1);

            this->indices.push_back(i * (numCols + 1) + j);
            this->indices.push_back((i + 1) * (numCols + 1) + j + 1);
            this->indices.push_back((i + 1) * (numCols + 1) + j);
        }
    }
    

    //set material
    material.ambient = 0.2;
    material.diffuse = 0.75;
    material.specular = 0.8;
    material.radiation = 0.5;
    
    //send the vertex & index info to buffers
    initBuffers(attribs);
    
    // set initial model transformation
    glm::mat4 scaleMat = glm::mat4(1);
    modelMat = glm::scale(scaleMat, glm::vec3(20, 20, 20)) * modelMat;
}

void Cube::render() { Model::render(); }
