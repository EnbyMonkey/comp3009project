#version 330

uniform mat4 vpMat;
uniform mat4 modelMat;
uniform mat4 lightPOVMat1;
uniform mat4 lightPOVMat2;

layout(location = 0) in vec4 vtxPos;
layout(location = 1) in vec3 vtxColour;
layout(location = 2) in vec3 vtxNormal;
layout(location = 3) in vec2 vtxUV;

out fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    vec2 uv;
    vec4 posFromLightPOV1;
    vec4 posFromLightPOV2;
} frag;


void main() {/**/
    // compute fragment position
    gl_Position = vpMat * modelMat * vtxPos;
    frag.position = (modelMat * vtxPos).xyz;


    // compute fragment normal
    //mat4 m = transpose(inverse(modelMat));
    mat4 m = inverse(modelMat);
    vec3 n = normalize(vtxNormal);
    frag.normal = normalize((m * vec4(n, 0)).xyz);
    //frag.normal = n;

    // compute fragment colour
    frag.colour = vtxColour;
    
    // compute fragment texture coordinates
    frag.uv = vtxUV;

    // compute fragment position from the light's POV
	frag.posFromLightPOV1 = lightPOVMat1 * modelMat * vtxPos;
    frag.posFromLightPOV2 = lightPOVMat2 * modelMat * vtxPos;
}
