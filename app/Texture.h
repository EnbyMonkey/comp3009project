#pragma once

#ifndef Texture_h
#define Texture_h

#include "defs.h"

class Texture {
public:
    Texture();
    ~Texture();

    //texture creation
    void loadImage(char const *fileName);
    void createDefaultTexture();
    void createDepthMap();
    
    void bind(int textureUnit);
    void bindBuffer(); //bind fbo associated with texture

    GLuint getID();
    GLuint getFBO();
    int getLocation();
    
    
private:
    float width; //texture dimensions
    float height;
    
    GLuint textureId; //texture handle
    int textureUnit; //texture unit it's bound to
    GLuint fbo; //frame buffer object associated with (if applicable)
};

#endif /* Texture_h */
