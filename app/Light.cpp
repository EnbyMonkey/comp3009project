#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 position, float ambient, float specular) {
    //test values for these to see what works best
    viewMat = glm::lookAt((float)100 * position, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    //projMat = glm::ortho(-(float)WINDOW_WIDTH/2, (float)WINDOW_WIDTH/2, -(float)WINDOW_HEIGHT/2, (float)WINDOW_HEIGHT/2, 0.1f, 1000.0f);
    
    lightData.position = position;
    lightData.direction = -position;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
    
    shadowMap = new Texture();
    shadowMap->createDepthMap();
}

/** Deconstructor **/
Light::~Light() {}


/**
 * Set the light's current direction
 *
 * @params
 *    dir  the light's new directionn as a vector
 */
void Light::setDirection(glm::vec3 dir) {
    lightData.direction = dir;
}

/**
 * Set the light's orthographic projection according to the view frustum
 *
 * @params
 *    fc  the vertices of the camera frustum 
 */
void Light::setOrthoProj(std::vector<glm::vec3> fc) {
    // transform the frustum to light space
    for (int i = 0; i < 8; ++i) {
        fc[i] = glm::vec3(viewMat * glm::vec4(fc[i], 1));
    }

    glm::vec3 vtx = fc[0];
    float min_x, min_y, max_x, max_y, min_z, max_z;

    min_x = max_x = vtx.x;
    min_y = max_y = vtx.y;
    min_z = max_z = vtx.z;

    for (int i = 1; i < 8; ++i) {
        vtx = fc[i];
        // look for minimum and maximum x, y values
        if (vtx.x < min_x) { min_x = vtx.x; }
        else if (vtx.x > max_x) { max_x = vtx.x; }
        if (vtx.y < min_y) { min_y = vtx.y; }
        else if (vtx.y > max_y) { max_y = vtx.y; }
        if (vtx.z < min_z) { min_z = vtx.z; }
        else if (vtx.z > max_z) { max_z = vtx.z; }
    }

    // set the orthogonal projection matrix
    projMat = projMat = glm::ortho(min_x, max_x, min_y, max_y, min_z, max_z);
}

/**
 * Bind the shadow map buffer
 */
void Light::bindShadowBuffer() {
    shadowMap->bindBuffer();
}


/**
 * Bind the shadow map texture
 */
void Light::bindShadowTexture() {
    shadowMap->bind(SHADOW_TEX_LOC);
}



/**
 * Get the light's current data
 *
 * @return
 *    a struct containing the light's attributes
 */
struct DirectionalLight Light::getLightInfo() {
    //if off
    return lightData;
}



/**
 * Get the light's point of view matrix
 *
 * @return
 *    a matrix of the light pov
 */
glm::mat4 Light::getLightPOV() {
    return projMat * viewMat;
}
