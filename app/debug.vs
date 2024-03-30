#version 330

layout (location = 0) in vec3 pos;
layout (location = 1) in vec2 texCoords;

out vec2 outTex;

void main() {
    outTex = texCoords;
    gl_Position = vec4(pos, 1);
}
