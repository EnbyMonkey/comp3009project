#version 330

uniform mat4 vpMat;
uniform mat4 modelMat;
uniform mat4 lightPOVMat;

in vec3 vtxPos;
in vec3 vtxColour;
in vec3 vtxNormal;
//in vec2 vtxTextureCoordinates;

out fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    //vec2 texture;
    vec4 posFromLightPOV;
} frag;


void main() {/**/
    // compute fragment position
    gl_Position = vpMat * modelMat * vec4(vtxPos, 1);
    frag.position = (modelMat * vec4(vtxPos, 1)).xyz;

    // compute fragment normal
    mat4 m = transpose(inverse(modelMat));
    vec3 n = normalize(vtxNormal);
    frag.normal = normalize((m * vec4(n, 0)).xyz);

    // compute fragment colour
    frag.colour = vtxColour;
    
    // compute fragment texture coordinates
    //frag.texture = vtxTextureCoordinates;

    // compute fragment position from the light's POV
	frag.posFromLightPOV = lightPOVMat * modelMat * vec4(vtxPos, 1.0f);/**/ // recompute from vtxPos just to be safe
    
    
    /*frag.colour = vtxColour;
    //gl_Position = lightPOVMat * modelMat * vec4(vtxPos, 1);
    //gl_Position = vpMat * modelMat * vec4(vtxPos, 1);*/
    //gl_Position = lightPOVMat * modelMat * vec4(vtxPos, 1);
}
