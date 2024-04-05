#version 330

struct DirectionalLight {
    vec3 direction;
    float ambient;
    float specular;   
};

uniform DirectionalLight light;

struct objMaterial {
    float ambient;
    float diffuse;
    float specular;
    float radiation;
};

uniform objMaterial material; 

in fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    vec2 uv;
    vec4 posFromLightPOV;
} frag;

uniform vec3 viewPos;

uniform sampler2DShadow shadowMap;
uniform sampler2D modelTexture;

uniform bool showShadow;
uniform bool showLight;

out vec4 colour;


float calcShadow(vec3 lightDir) {
    float shadow = 1;
    
    vec3 lightPOVCoordinates = frag.posFromLightPOV.xyz / frag.posFromLightPOV.w; // convert to clip space
    
    if (lightPOVCoordinates.z <= 1) { //only compute shadow if within frustrum/light POV
        lightPOVCoordinates = (lightPOVCoordinates + 1) / 2; // scale coordinates to get in range [0, 1]
        float currDepth = lightPOVCoordinates.z; // the z coordinate stores the distance of the fragment from the light
        float acne = max(0.0025 * (1 - dot(frag.normal, lightDir)), 0.0005);
        
        vec2 poissonDisk[4] = vec2[](
             vec2( -0.94201624, -0.39906216 ),
             vec2( 0.94558609, -0.76890725 ),
             vec2( -0.094184101, -0.92938870 ),
             vec2( 0.34495938, 0.29387760 )
         );
        
        
        for (int i=0;i<4;i++){
            shadow -= 0.2*(1.0-texture( shadowMap, vec3(lightPOVCoordinates.xy + poissonDisk[i]/700.0,  lightPOVCoordinates.z-acne )));
        }
    }
    
    return shadow;
}


void main() {
    vec3 fragColour = texture(modelTexture, frag.uv).rgb * frag.colour;
    
    //don't show light or shadow
    if(!showLight && !showShadow) {
        colour = vec4(fragColour, 1);
        return;
    }
    //only show shadow
    if(!showLight) {
        float shadow = calcShadow( normalize(light.direction));
        colour = vec4(shadow * fragColour, 1);
        return;
    }
    //show light and maybe shadow:
    
    // ambient
    vec3 ambient = light.ambient * material.ambient * fragColour;
    //vec3 ambient = vec3(0); // for debugging
    
    // diffuse
    vec3 lightDir = normalize(light.direction); // get light direction ( = - light position)
    vec3 normal = normalize(frag.normal); // normalize fragment normal
    float diff = clamp(dot(normal, -lightDir), 0, 1);
    
    vec3 diffuse = diff * material.diffuse * fragColour;
    
    
    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    float spec = 0;
    
    // half-vector
    vec3 halfwayDir = normalize(-lightDir + viewDir);
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular);
    
    vec3 specular = spec * material.specular * fragColour;
    
    
    // calculate shadow
    float shadow = 1; //opposite - "visibility"
    
    if(showShadow) shadow = calcShadow(lightDir);
    
    // final colour value
    colour = vec4(ambient + shadow * diffuse + shadow * specular, 1);
}

