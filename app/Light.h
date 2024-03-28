#pragma once
#ifndef Light_h
#define Light_h

#include "defs.h"

struct pointLight { //rename this
    glm::vec3 direction;
    float ambient;
    float specular;
};
typedef struct pointLight pointLight;


class Light {
public:
    Light(glm::vec3 direction, float ambient, float specular);
    ~Light();
    
    void setDirection(glm::vec3 dir);
    
    glm::mat4 getLightPOV();
    struct pointLight getLightInfo();
    unsigned int getShadowBuffer();
    unsigned int getShadowTexture();
    
private:
    glm::mat4 lightMat;
    glm::mat4 projMat;
    struct pointLight lightData;
    bool on;
    
    unsigned int shadowMapFBO; //frame buffer obj
    unsigned int shadowMap; //texture handle
    
    void setShadowBuffer();
};

#endif /* Light_h */
