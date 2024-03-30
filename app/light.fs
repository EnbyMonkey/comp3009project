#version 330

struct pointLight {
    vec3 direction;
    float ambient;
    float specular;   
};

uniform pointLight light;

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
    vec4 lightPosition;
} frag;

uniform vec3 viewPos;
uniform sampler2D shadowMap;

out vec4 colour;

void main2() {
    colour = vec4(frag.colour, 1);
}

void main1() {
    // compute light stuff
   // vec3 viewPos2 = light.direction;

    // ambient
    vec3 ambient = light.ambient * material.ambient * frag.colour;

    // diffuse
    vec3 lightDir = normalize(-light.direction);
    vec3 normal = normalize(frag.normal);
    float diff = max(dot(normal, -lightDir), 0);
    diff = clamp(dot(normal, -lightDir), 0, 1);
    vec3 diffuse = diff * material.diffuse * frag.colour;

    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    float spec = 0;

    // half-vector
    vec3 halfwayDir = normalize(-lightDir + viewDir);
    spec = max(dot(normal, halfwayDir), 0);
    spec = pow(spec, light.specular);
    
    vec3 specular = spec * material.specular * frag.colour;
    
    // final colour value
    colour = vec4(ambient + diffuse + specular, 1);
    
}


void main() {
    // compute light stuff
    //are we doing -light direction in the right places? I dunno bestie

    // ambient
    vec3 ambient = light.ambient * material.ambient * frag.colour;

    // diffuse
    vec3 lightDir = normalize(-light.direction);
    vec3 normal = normalize(frag.normal);
    float diff = max(dot(normal, -lightDir), 0);
    diff = clamp(dot(normal, -lightDir), 0, 1);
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
    vec3 lightCoordinates = frag.lightPosition.xyz / frag.lightPosition.w; // convert to clip space
    
    if (lightCoordinates.z <= 1) {
        lightCoordinates = (lightCoordinates + 1) / 2; // scale coordinates to get in range [0, 1]
        float currDepth = lightCoordinates.z; // the z coordinate stores the distance of the fragment from the light
        float acne = max(0.025 * (1 - dot(frag.normal, lightDir)), 0.0005); // fiddle until shadow acne is cured

        // check if neighbouring pixels will be in shadow
        // if so, increase shadow at this pixel to create more realistic shadowing
        /**/int sampleRadius = 2; // check pixels in a 5x5 grid centered at current pixel
        vec2 pixelSize = 1 / textureSize(shadowMap, 0);

        // we're essentially applying a 5x5 avergaing filter at the current pixel
        for (int y = -sampleRadius; y <= sampleRadius; ++y) {
            for (int x = -sampleRadius; x <= sampleRadius; ++x) {
                // the shadowMap stores depth information for all pixel fragments
                // check the depth value for the neighbouring pixels
                float neighbourDepth = texture(shadowMap, lightCoordinates.xy + vec2(x, y) * pixelSize).r;
                if (currDepth > neighbourDepth + acne) {
                    // increase shadow
                    shadow += 1;
                }
            }
        }
        shadow /= pow((sampleRadius * 2 + 1), 2); // we sampled 25 points, so divide by 25 to get average/**/
        //simple test
        /*float closestDepth = texture(shadowMap, lightCoordinates.xy).r;
        if (currDepth > closestDepth) {
            shadow = 1;
        }*/
    }

    // final colour value
    colour = vec4(ambient + diffuse * (1 - shadow) + specular * (1 - shadow), 1);
    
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
    
}


/*#version 330 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

uniform sampler2D floorTexture;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool blinn;

void main()
{           
    vec3 color = texture(floorTexture, fs_in.TexCoords).rgb;
    // ambient
    vec3 ambient = 0.05 * color;
    // diffuse
    vec3 lightDir = normalize(lightPos - fs_in.FragPos);
    vec3 normal = normalize(fs_in.Normal);
    float diff = max(dot(lightDir, normal), 0.0);
    vec3 diffuse = diff * color;
    // specular
    vec3 viewDir = normalize(viewPos - fs_in.FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = 0.0;
    if(blinn)
    {
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    }
    else
    {
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), 8.0);
    }
    vec3 specular = vec3(0.3) * spec; // assuming bright white light color
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}*/
