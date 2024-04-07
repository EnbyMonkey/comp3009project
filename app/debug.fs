#version 330

in vec3 fragColour;
in vec2 fragUV;

uniform sampler2D modelTexture;
uniform bool showDepth;

out vec4 colour;

void main(){
    if(showDepth) {
        colour = vec4(vec3(gl_FragCoord.z), 1);
    }
    else {
        colour = vec4(texture(modelTexture, fragUV).rgb * fragColour, 1);
    }
}
