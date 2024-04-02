#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


Texture::Texture() { glGenTextures(1, &textureId); }

Texture::~Texture() {}



/**************************************************************************************/
//  load a texture


void Texture::createDepthMap() {
    
    // generate the texture
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 1024, 1024, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);//GL_DEPTH_COMPONENT32F
    
    // set the repeat behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set the sampling behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //test
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_NONE);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    //glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE, GL_LUMINANCE);
    
    //set frame buffer to texture created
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
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Texture::loadImage( char *imageFileName, GLuint texTarget) {
    int width, height;
    int numChannels, pixelFormat = 0;
    unsigned char* image = NULL;

    //bind current texture
    glBindTexture(GL_TEXTURE_2D, textureId);

    //load the image & get info
    image = stbi_load(imageFileName, &width, &height, &numChannels, 0);
    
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
    //set this to the active texture
    glActiveTexture(textureUnit);
    
    //bind the texture to it
    glBindTexture(GL_TEXTURE_2D, textureId);
    this->textureUnit = textureUnit;
}



GLuint Texture::getID() { return textureId; }

GLuint Texture::getFBO() { return fbo; }

GLuint Texture::getLocation() { return textureUnit - GL_TEXTURE0; }
