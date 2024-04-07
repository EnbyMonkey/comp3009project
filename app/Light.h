#pragma once
#ifndef Light_h
#define Light_h

#include "defs.h"
#include "Texture.h"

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
    void setOrthoProj(std::vector<glm::vec3> fc);
    void bindShadowBuffer();
    void bindShadowTexture(int location);
    
    glm::mat4 getLightPOV();
    struct DirectionalLight getLightInfo();
    unsigned int getShadowBuffer();
    unsigned int getShadowTexture();
    
private:
    glm::mat4 viewMat;
    glm::mat4 projMat;
    struct DirectionalLight lightData;
    bool on;
    
    Texture *shadowMap;
};

#endif /* Light_h */
