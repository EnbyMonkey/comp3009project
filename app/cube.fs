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
} frag;

uniform vec3 viewPos;

out vec4 colour;

void main() {
    // compute light stuff
    //are we doing -light direction in the right places?

    // ambient
    vec3 ambient = light.ambient * material.ambient * frag.colour;

    // diffuse
    vec3 lightDir = normalize(light.direction);
    vec3 normal = normalize(frag.normal);
    float diff = max(dot(lightDir, normal), 0);
    vec3 diffuse = diff * material.diffuse * frag.colour;

    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = 0;

    // half-vector
    vec3 halfwayDir = normalize(lightDir + viewDir);
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular); //mat shine here then light spec below?
    
    vec3 specular = spec * material.specular * frag.colour;
    
    // final colour value
    colour = vec4(ambient + diffuse + specular, 1);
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
