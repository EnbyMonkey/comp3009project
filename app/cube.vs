#version 120

uniform mat4 vpMat;

attribute vec3 aPos;
//attribute vec3 aColor;

varying vec3 ourColor; // output a color to the fragment shader

void main() {
    gl_Position = vpMat*vec4(aPos, 1.0);
    ourColor = vec3(0.5, 0, 0);
}
