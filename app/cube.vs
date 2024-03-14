#version 330

uniform mat4 mvpMat;

in vec3 vtxPos;
in vec3 vtxColour;

out vec3 fragColour; // output a color to the fragment shader

void main() {
    gl_Position = mvpMat*vec4(vtxPos, 1.0);
    fragColour = vtxColour;
}
