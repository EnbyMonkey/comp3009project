#version 330

layout(location = 0) in vec4 vtxPos;

uniform mat4 lightPOVMat;
uniform mat4 modelMat;

void main() {
    gl_Position = lightPOVMat * modelMat * vtxPos;
}
