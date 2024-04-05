#version 330

in vec3 fragColour;
in vec2 fragUV;

uniform sampler2D modelTexture;
uniform int display;

out vec4 colour;

void main(){
    if(display == 0) { //show colour
        <#statements#>
    }
    //colour = vec4(texture(modelTexture, fragUV).rgb * fragColour, 1);
    colour = vec4(vec3(gl_FragCoord.z), 1); //show depth
}
