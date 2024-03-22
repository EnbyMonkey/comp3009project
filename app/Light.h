#ifndef Light_hpp
#define Light_hpp

#include "defs.h"

struct pointLight {
    glm::vec3 position;
    glm::vec3 colour;
    glm::vec3 ambient;
    float specular;
} pointLight;


class Light {
public:
    Light(glm::vec3 position, glm::vec3 colour,  glm::vec3 ambient, float specular);
    ~Light();
    
    void setPosition(glm::vec3 pos);
    void setColour(glm::vec3 colour);
    
    struct pointLight getLightInfo();
    
    
private:
    struct pointLight lightData;
    //attenuation maybe
    
    bool on;
};

#endif /* Light_h */
