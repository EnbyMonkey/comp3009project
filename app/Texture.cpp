#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int textureNum = 0;

Texture::Texture() {
    glGenTextures(1, &textureId); }

Texture::~Texture() {}



/**
 * Set the texture to a depth map bound to a fbo
 */
void Texture::createDepthMap() {
    // generate the texture
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 1024, 1024, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    
    
    //define texture min & max properties
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    
    //define texture wrap propery
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    
    float borderColour[] = {1, 1, 1, 1};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColour); //white border
    
    
    //create & set frame buffer to texture created
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, textureId, 0);
    
    //check buffer for errors
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        printf("Frame buffer error: %d \n", glCheckFramebufferStatus(GL_FRAMEBUFFER));
    }
    
    //not rendering colour
    glReadBuffer(GL_NONE);
    glDrawBuffer(GL_NONE);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0); //release
}



/**
 * Set the texture to an image
 *
 * @params
 *    fileName     the filename of the image to load
 */
void Texture::loadImage(char *fileName) {
    int width, height;
    int numChannels, pixelFormat = 0;
    unsigned char* image = NULL;

    //bind current texture
    glBindTexture(GL_TEXTURE_2D, textureId);

    //load the image & get info
    image = stbi_load(fileName, &width, &height, &numChannels, 0);
    
    if(image == NULL) {
        printf("Error loading image. %s\n", stbi_failure_reason());
        exit(-1);
    }
    
         if (numChannels == 1) pixelFormat = GL_RED;
    else if (numChannels == 3) pixelFormat = GL_RGB;
    else if (numChannels == 4) pixelFormat = GL_RGBA;
    
    //put image into texture
    glTexImage2D(GL_TEXTURE_2D, 0, pixelFormat, width, height, 0, pixelFormat, GL_UNSIGNED_BYTE, image);

    //delete image
    stbi_image_free(image);
    image = NULL;
    
    
    // set the repeat behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    // set the sampling behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    //add mipmap etc. settings
}



void Texture::bind(int textureUnit) {
    //set the active texture
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    this->textureUnit = textureUnit;
    
    //bind the texture to it
    glBindTexture(GL_TEXTURE_2D, textureId);
}

void Texture::bindBuffer() {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
}



GLuint Texture::getID() { return textureId; }

GLuint Texture::getFBO() { return fbo; }

int Texture::getLocation() { return textureUnit - GL_TEXTURE0; }
