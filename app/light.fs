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
    //vec2 texture;
    vec4 posFromLightPOV;
} frag;

uniform vec3 viewPos;
uniform sampler2D shadowMap;

out vec4 colour;

void main3() {
    colour = vec4(frag.colour, 1);
}

void main() {
   // compute light stuff

    // ambient
    vec3 ambient = light.ambient * material.ambient * frag.colour;
    //vec3 ambient = vec3(0); // for debugging

    // diffuse
    vec3 lightDir = normalize(light.direction); // get light direction ( = - light position)
    vec3 normal = normalize(frag.normal); // normalize fragment normal
    float diff = clamp(dot(normal, -lightDir), 0, 1);

    vec3 diffuse = diff * material.diffuse * frag.colour;
    //vec3 diffuse = vec3(0.1);

    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    float spec = 0;

    // half-vector
    vec3 halfwayDir = normalize(-lightDir + viewDir);
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular);
    
    vec3 specular = spec * material.specular * frag.colour;
    
    // final colour value
    colour = vec4(ambient + diffuse + specular, 1);
    
}


void main5() {
    // compute light stuff

    // ambient
    vec3 ambient = light.ambient * material.ambient * frag.colour;
    //vec3 ambient = vec3(0); // for debugging

    // diffuse
    vec3 lightDir = normalize(light.direction); // get light direction ( = - light position)
    vec3 normal = normalize(frag.normal); // normalize fragment normal
    float diff = clamp(dot(normal, -lightDir), 0, 1);

    vec3 diffuse = diff * material.diffuse * frag.colour;


    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    float spec = 0;

    // half-vector
    vec3 halfwayDir = normalize(-lightDir + viewDir);
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular);
    
    vec3 specular = spec * material.specular * frag.colour;
    
    
    // calculate shadow
    float shadow = 0;
    vec3 lightPOVCoordinates = frag.posFromLightPOV.xyz / frag.posFromLightPOV.w; // convert to clip space
    
    if (lightPOVCoordinates.z <= 1) { // what is this?!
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
        shadow /= pow((sampleRadius * 2 + 1), 2); // we sampled 25 points, so divide by 25 to get average/**/
        //simple test
        /*float closestDepth = texture(shadowMap, lightPOVCoordinates.xy).r;
        if (currDepth > closestDepth) {
            shadow = 1;
        }*/
    }

    // final colour value
    //colour = vec4(ambient + diffuse * (1 - shadow) + specular * (1 - shadow), 1); // to debug light
    colour = vec4(ambient + diffuse + specular, 1);
    
    //colour = vec4(0 + shadow, 0 + shadow, 0 + shadow, 0 + shadow);
    
    //lightCoordinates = (lightCoordinates + 1) / 2;
    //float test = texture(shadowMap, lightCoordinates.xy).r;
    //float test = texture(shadowMap, frag.position.xy).r;
    //colour = vec4(vec3(test), 1);
    
    //show depth values
    /*float near = 0.1;
    float far = 1000;
    float depth = gl_FragCoord.z;
    float z = depth * 2.0 - 1.0;
    depth = (2.0 * near * far) / (far + near - z * (far - near));
    depth = depth / far;
                                 
    colour = vec4(vec3(depth), 1);*/
    
    /*shadow = 0;
    vec3 uv = frag.posFromLightPOV.xyz / frag.posFromLightPOV.w;
    uv = (uv + 1) / 2;
    float currDepth = uv.z;
    
    float closestDepth = texture(shadowMap, uv.xy).r;
    if (currDepth < closestDepth) {
        shadow = 1;
    }
    colour = vec4(vec3(shadow), 1);*/
}
