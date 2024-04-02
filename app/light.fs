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

uniform sampler2D shadowMap;
uniform sampler2D modelTexture;

out vec4 colour;


void main() { // compute light stuff
    vec3 fragColour = texture(modelTexture, frag.uv).rgb * frag.colour;
    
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
    float shadow = 0;
    vec3 lightPOVCoordinates = frag.posFromLightPOV.xyz / frag.posFromLightPOV.w; // convert to clip space
    
    if (lightPOVCoordinates.z <= 1) {
        lightPOVCoordinates = (lightPOVCoordinates + 1) / 2; // scale coordinates to get in range [0, 1]
        float currDepth = lightPOVCoordinates.z; // the z coordinate stores the distance of the fragment from the light
        float acne = max(0.025 * (1 - dot(frag.normal, lightDir)), 0.0005); // fiddle until shadow acne is cured
        
        // check if neighbouring pixels will be in shadow
        // if so, increase shadow at this pixel to create more realistic shadowing
        int sampleRadius = 2; // check pixels in a 5x5 grid centered at current pixel
        vec2 pixelSize = 1 / textureSize(shadowMap, 0);
        
        // we're essentially applying a 5x5 avergaing filter at the current pixel
        for (int y = -sampleRadius; y <= sampleRadius; ++y) {
            for (int x = -sampleRadius; x <= sampleRadius; ++x) {
                // the shadowMap stores depth information for all pixel fragments
                // check the depth value for the neighbouring pixels
                float neighbourDepth = texture(shadowMap, lightPOVCoordinates.xy + vec2(x, y) * pixelSize).r;
                if (currDepth > neighbourDepth + acne) {
                    // increase shadow
                    shadow += 1;
                }
            }
        }
        shadow /= pow((sampleRadius * 2 + 1), 2); // we sampled 25 points, so divide by 25 to get average
    }
    
    // final colour value
    colour = vec4(ambient + diffuse * (1 - shadow) + specular * (1 - shadow), 1);
}
