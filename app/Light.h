#pragma once
#ifndef Light_h
#define Light_h

#include "defs.h"

struct pointLight {
    glm::vec3 position;
    glm::vec3 colour;
    glm::vec3 ambient;
    float specular;
};
typedef struct pointLight pointLight;


class Light {
public:
    Light(glm::vec3 position, glm::vec3 colour,  glm::vec3 ambient, float specular);
    ~Light();
    
    void setPosition(glm::vec3 pos);
    void setColour(glm::vec3 colour);
    
    struct pointLight getLightInfo();
    
    
private:
    struct pointLight lightData;
    bool on;
};

#endif /* Light_h */
