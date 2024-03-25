#version 330

uniform mat4 vpMat;
uniform mat4 modelMat;

in vec3 vtxPos;
in vec3 vtxColour;
in vec3 vtxNormal;
//in vec2 vtxTextureCoordinates;

out fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    //vec2 texture;
} frag;

out vec3 fragColour; // output a color to the fragment shader

void main() {
    gl_Position = vpMat * modelMat * vec4(vtxPos, 1.0);
    
    frag.position = gl_Position.xyz;
    frag.colour = vtxColour;
    frag.normal = vtxNormal;
    //frag.texture = vtxTextureCoordinates;
}
