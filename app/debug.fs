#version 330

in vec2 outTex;

uniform sampler2D depthMap;

out vec4 colour;

void main() {
    float depthValue = texture(depthMap, outTex).r;
    colour = vec4(1, 1, 1, 1);
}
