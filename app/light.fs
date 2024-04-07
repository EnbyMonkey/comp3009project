#version 330

struct DirectionalLight {
    vec3 direction;
    float ambient;
    float specular;   
};

struct objMaterial {
    float ambient;
    float diffuse;
    float specular;
    float radiation;
};

in fragmentAttributes {
    vec3 position;
    vec3 colour;
    vec3 normal;
    vec2 uv;
    vec4 posFromLightPOV1;
    vec4 posFromLightPOV2;
} frag;


uniform vec3 viewPos;
uniform DirectionalLight light1;
uniform DirectionalLight light2;
uniform bool twoLights;
uniform vec3 lightIntensity = vec3(0.5, 0.5, 0.5);

uniform sampler2DShadow shadowMap1;
uniform sampler2DShadow shadowMap2;

uniform objMaterial material;
uniform sampler2D modelTexture;

uniform bool showShadow;
uniform bool showLight;
uniform bool showAliasing;

out vec4 colour;


//calculate how dark a fragment should be due to shadow
float calcShadow(sampler2DShadow shadowMap, vec3 lightDir, vec4 posFromLightPOV) {
    float shadow = 1;
    
    vec3 lightPOVCoordinates = posFromLightPOV.xyz;
    
    if (lightPOVCoordinates.z <= 1) { //only compute shadow if within frustrum/light POV
        lightPOVCoordinates = (lightPOVCoordinates + 1) / 2; // scale coordinates to get in range [0, 1]
        float currDepth = lightPOVCoordinates.z; // the z coordinate stores the distance of the fragment from the light
        
        float acne = 0.02; //shadow bias
        lightPOVCoordinates.z -= acne;
        
        if(showAliasing) { //just use single value/no anti-aliasing
            shadow -= 0.8 * (1.0 - texture(shadowMap, vec3(lightPOVCoordinates.xy, lightPOVCoordinates.z)));
            return shadow;
        }
        
        
        //use poisson disk sampling distribution for anti-aliasing
        vec2 poissonDisk[16] = vec2[]( 
           vec2(-0.94201624,  -0.39906216),
           vec2( 0.94558609,  -0.76890725),
           vec2(-0.094184101, -0.92938870),
           vec2( 0.34495938,   0.29387760),
           vec2(-0.91588581,   0.45771432),
           vec2(-0.81544232,  -0.87912464),
           vec2(-0.38277543,   0.27676845),
           vec2( 0.97484398,   0.75648379),
           vec2( 0.44323325,  -0.97511554),
           vec2( 0.53742981,  -0.47373420),
           vec2(-0.26496911,  -0.41893023),
           vec2( 0.79197514,   0.19090188),
           vec2(-0.24188840,   0.99706507),
           vec2(-0.81409955,   0.91437590),
           vec2( 0.19984126,   0.78641367),
           vec2( 0.14383161,  -0.14100790)
        );
        
        int sampleNum = 16; //check this many nearby texels
        float maxShadow = 0.8; //don't go darker than this
        float spread = 700.0;
        
        for (int i = 0; i < sampleNum; i++){
            shadow -= (maxShadow/sampleNum) * (1.0 - texture(shadowMap, vec3(lightPOVCoordinates.xy + poissonDisk[i]/spread,  lightPOVCoordinates.z)));
        }
    }
    return shadow;
}


//Calculate fragment colour given a directional light
vec3 calcLight(DirectionalLight light, sampler2DShadow shadowMap, vec3 fragColour, vec4 posFromLightPOV) {
    // ambient
    vec3 ambient = light.ambient * material.ambient * fragColour;
    
    // diffuse
    vec3 lightDir = normalize(light.direction); // get light direction ( = - light position)
    vec3 normal = normalize(frag.normal); // normalize fragment normal
    float diff = clamp(dot(normal, -lightDir), 0, 1);

    vec3 diffuse = diff *material.diffuse * fragColour;
    
    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    float spec = 0;
    
    // half-vector
    vec3 halfwayDir = normalize(-lightDir + viewDir);
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular);
    
    vec3 specular = spec * material.specular * fragColour;
    
    // calculate shadow
    float shadow = 1; //"visibility"
    
    if(showShadow) shadow = calcShadow(shadowMap, lightDir, posFromLightPOV);
    
    // final colour value
    return (ambient + shadow * diffuse + shadow * specular) * lightIntensity;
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
        float shadow1 = calcShadow(shadowMap1, normalize(light1.direction), frag.posFromLightPOV1);
        float shadow2 = calcShadow(shadowMap2, normalize(light2.direction), frag.posFromLightPOV2);
        colour = vec4((shadow1 + shadow2) * fragColour * lightIntensity, 1);
        return;
    }
    //show light and maybe shadow:
    vec3 colour1 = calcLight(light1, shadowMap1, fragColour, frag.posFromLightPOV1);
    vec3 colour2 = vec3(0, 0, 0);
    
    if(twoLights) {
        colour2 = calcLight(light2, shadowMap2, fragColour, frag.posFromLightPOV2);
    }
    else { //increase first light intensity
        colour1 = colour1 / lightIntensity;
    }
    
    //final colour!
    colour = vec4(colour1 + colour2, 1);
}

