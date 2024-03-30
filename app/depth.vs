#version 330

in vec3 pos;

uniform mat4 lightPOVMat;
uniform mat4 modelMat;

void main() {
    gl_Position = lightPOVMat * modelMat * vec4(pos, 1);
}
