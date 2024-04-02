#pragma once

#ifndef Texture_h
#define Texture_h

#include "defs.h"

class Texture {
public:
    Texture();
    ~Texture();

    void loadImage(char *imageFileName, GLuint texTarget);
    void createDepthMap();
    
    void bind(int textureUnit);

    GLuint getID();
    GLuint getFBO();
    GLuint getLocation();
    
    
private:
    GLuint textureId; //texture handle
    int textureUnit; //texture unit it's bound to
    GLuint fbo; //frame buffer object associated with if (if applicable)
};

#endif /* Texture_h */
