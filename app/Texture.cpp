#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


Texture::Texture() { glGenTextures(1, &textureId); }

Texture::~Texture() {}


/**
 * Set the texture to an image
 *
 * @params
 *    fileName     the filename of the image to load
 */
void Texture::loadImage(char const *fileName) {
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
    
    this->width = width;
    this->height = height;
    
         if (numChannels == 1) pixelFormat = GL_RED;
    else if (numChannels == 3) pixelFormat = GL_RGB;
    else if (numChannels == 4) pixelFormat = GL_RGBA;
    
    
    //put image into texture
    glTexImage2D(GL_TEXTURE_2D, 0, pixelFormat, width, height, 0, pixelFormat, GL_UNSIGNED_BYTE, image);

    //delete image
    stbi_image_free(image);
    image = NULL;
    
    
    //set the repeat behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    //set the sampling behaviour & mipmap
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}



/**
 * In order to render objects that don't have a texture efficiently,
 * a 1x1 white texture is used so that they can use the same shader
 */
void Texture::createDefaultTexture() {
    width = 1;
    height = 1;
    
    //create white pixel
    unsigned char* texels = new unsigned char[4];
    std::fill(texels, texels+4, '\377'); //fill with "1"

    //bind current texture
    glBindTexture(GL_TEXTURE_2D, textureId);

   //put colour into texture
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texels);

    //set the repeat behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}


/**
 * Set the texture to a depth map bound to a fbo
 */
void Texture::createDepthMap() {
    width = MAP_WIDTH;
    height = MAP_HEIGHT;
    
    // generate the texture
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    
    
    //define texture min & max properties
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    //define texture wrap propery
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    
    float borderColour[] = {1, 1, 1, 1}; //white border
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColour);
    
    //define texture comparison
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_R_TO_TEXTURE);
    
    //create & set frame buffer to texture created
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, textureId, 0);
    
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
 * Bind the texture to a specific texture unit
 *
 * @params
 *    textureUnit  integer from 0 which is the location
 *                 of the texture
 */
void Texture::bind(int textureUnit) {
    //set the active texture
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    this->textureUnit = textureUnit;
    
    //bind the texture to it
    glBindTexture(GL_TEXTURE_2D, textureId);
}


/**
 * Make the texture's FBO the current frame buffer
 */
void Texture::bindBuffer() {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    //set the viewport size to the texture's size
    glViewport(0, 0, width, height);
}



GLuint Texture::getID() { return textureId; }

GLuint Texture::getFBO() { return fbo; }

int Texture::getLocation() { return textureUnit - GL_TEXTURE0; }
