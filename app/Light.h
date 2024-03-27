#pragma once
#ifndef Light_h
#define Light_h

#include "defs.h"

struct pointLight {
    glm::vec3 position;
    float ambient;
    float specular;
};
typedef struct pointLight pointLight;


class Light {
public:
    Light(glm::vec3 position, float ambient, float specular);
    ~Light();
    
    void setPosition(glm::vec3 pos);
    
    struct pointLight getLightInfo();
    
    
private:
    struct pointLight lightData;
    bool on;
};

#endif /* Light_h */
