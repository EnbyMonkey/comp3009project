#version 330

uniform mat4 modelMat;
uniform mat4 lightPOVMat;

layout(location = 0) in vec4 vtxPos;
layout(location = 1) in vec3 vtxColour;
layout(location = 2) in vec3 vtxNormal;

out vec3 fragColour;

void main(){
    // transform the vertex position
    gl_Position = lightPOVMat * modelMat * vtxPos;

    // set the colour
    fragColour = vtxColour;
}
