#version 120

uniform mat4 vpMat;

attribute vec3 vtxPos;
attribute vec3 vtxColour;

varying vec3 fragColour; // output a color to the fragment shader

void main() {
    gl_Position = vpMat*vec4(vtxPos, 1.0);
    fragColour = vtxColour;
}
