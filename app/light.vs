#version 330

uniform mat4 vpMat;
uniform mat4 modelMat;
uniform mat4 lightMat;

in vec3 vtxPos;
in vec3 vtxColour;
in vec3 vtxNormal;
//in vec2 vtxTextureCoordinates;

out fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    //vec2 texture;
    vec4 lightPosition; // posLightPOV
} frag;


void main() {/**/
    mat4 m;
    m = transpose(inverse(modelMat));
    vec3 n = normalize(vtxNormal);
    
    frag.normal = n;
    frag.normal = normalize((m * vec4(n, 0)).xyz);
    
    gl_Position = modelMat * vec4(vtxPos, 1);
    frag.position = gl_Position.xyz;
    gl_Position = vpMat * gl_Position;
    
    frag.colour = vtxColour;
    
    //frag.texture = vtxTextureCoordinates;

    // Calculates the position of the light fragment for the fragment shader
	frag.lightPosition = lightMat * vec4(frag.position, 1.0f);/**/
    
    
    /*frag.colour = vtxColour;
    //gl_Position = lightMat * modelMat * vec4(vtxPos, 1);
     gl_Position = vpMat * modelMat * vec4(vtxPos, 1);*/
    //gl_Position = lightMat * modelMat * vec4(vtxPos, 1);
}
