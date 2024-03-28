#version 330

uniform mat4 vpMat;
uniform mat4 modelMat;

in vec3 vtxPos;
in vec3 vtxColour;
in vec3 vtxNormal;
in vec2 vtxTextureCoordinates;

out fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    vec2 texture;
    vec4 lightPosition; // I don't know what this is for
} frag;


void main() {
    mat4 m;
    m = transpose(inverse(modelMat));
    vec3 n = normalize(vtxNormal);
    
    frag.normal = n;
    frag.normal = normalize((m * vec4(n, 0)).xyz);
    
    gl_Position = modelMat * vec4(vtxPos, 1);
    frag.position = gl_Position.xyz;
    gl_Position = vpMat * gl_Position;
    
    frag.colour = vtxColour;
    
    /*gl_Position = vpMat * modelMat * vec4(vtxPos, 1.0);
    
    frag.position = gl_Position.xyz;
    frag.colour = vtxColour;
    frag.normal = vtxNormal;*/
    
    frag.texture = vtxTextureCoordinates;

    // Calculates the position of the light fragment for the fragment shader
	fragPosLight = lightProjection * vec4(crntPos, 1.0f);
}
