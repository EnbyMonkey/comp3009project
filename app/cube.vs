#version 120

layout(location = 0) attribute vec3 aPos;   // the position variable has attribute position 0
layout(location = 1) attribute vec3 aColor; // the color variable has attribute position 1

varying vec3 ourColor; // output a color to the fragment shader

void main() {
    gl_Position = vec4(aPos, 1.0);
    ourColor = aColor;
}