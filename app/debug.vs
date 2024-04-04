#version 330

uniform mat4 modelMat;
uniform mat4 lightPOVMat;

layout(location = 0) in vec4 vtxPos;
layout(location = 1) in vec3 vtxColour;
layout(location = 2) in vec3 vtxNormal;
layout(location = 3) in vec2 vtxUV;

out vec3 fragColour;
out vec2 fragUV;

void main(){
    // transform the vertex position
    gl_Position = lightPOVMat * modelMat * vtxPos;

    // set the colour
    fragColour = vtxColour;
    fragUV = vtxUV;
}
