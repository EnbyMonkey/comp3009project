#version 330

struct pointLight {
    vec3 position;      
    vec3 colour;   
    vec3 ambient;       
    float specular;   
};

uniform pointLight light;

struct objMaterial {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular; 
    vec3 radiation; 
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

    // ambient
    vec3 ambient = light.ambient * material.ambient * light.colour;

    // diffuse
    vec3 lightDir = normalize(light.position - frag.position);
    vec3 normal = normalize(frag.normal);
    float diff = max(dot(lightDir, normal), 0);
    vec3 diffuse = diff * material.diffuse * light.colour;

    // specular
    vec3 viewDir = normalize(viewPos - frag.position);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = 0;

    // half-vector
    vec3 halfwayDir = normalize(lightDir + viewDir);  
    spec = pow(max(dot(normal, halfwayDir), 0), light.specular);
    
    vec3 specular = material.specular * spec * light.colour ;
    
    // final colour value
    colour = vec4(ambient + diffuse + specular, 1);
    colour *= vec4(frag.colour, 1);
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
