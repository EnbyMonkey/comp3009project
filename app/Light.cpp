#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 position, glm::vec3 colour,  glm::vec3 ambient, float specular) {
    lightData.position = position;
    lightData.colour = colour;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
}

/** Deconstructor **/
Light::~Light() {}


/**
 * Set the light's current position
 *
 * @params
 *    pos  point to set light as a vector
 */
void Light::setPosition(glm::vec3 pos) {
    lightData.position = pos;
}

/**
 * Set the light's colour
 *
 * @params
 *    colour  rgb value of light as a vector
 */
void Light::setColour(glm::vec3 colour) {
    lightData.colour = colour;
}


/**
 * Get the light's current data
 *
 * @return
 *    a struct containing the light's attributes
 */
struct pointLight Light::getLightInfo() {
    //if off
    return lightData;
}
