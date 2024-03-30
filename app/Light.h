#pragma once
#ifndef Light_h
#define Light_h

#include "defs.h"

struct DirectionalLight {
    glm::vec3 position;
    glm::vec3 direction;
    float ambient;
    float specular;
};
typedef struct DirectionalLight DirectionalLight;


class Light {
public:
    Light(glm::vec3 position, float ambient, float specular);
    ~Light();
    
    void setDirection(glm::vec3 dir);
    
    glm::mat4 getLightPOV();
    struct DirectionalLight getLightInfo();
    unsigned int getShadowBuffer();
    unsigned int getShadowTexture();
    
private:
    glm::mat4 viewMat;
    glm::mat4 projMat;
    struct DirectionalLight lightData;
    bool on;
    
    unsigned int shadowMapFBO; //frame buffer obj
    unsigned int shadowMap; //texture handle
    
    void setShadowBuffer();
};

#endif /* Light_h */
