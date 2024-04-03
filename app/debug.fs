#version 330

in vec3 fragColour;
out vec4 colour;

void main(){
    colour = vec4(fragColour, 1);
    //colour = vec4(vec3(gl_FragCoord.z), 1);
    
    /*float near = 0.1;
    float far = 1000;
    float depth = gl_FragCoord.z;
    float z = depth * 2.0 - 1.0;
    depth = (2.0 * near * far) / (far + near - z * (far - near));
    depth = depth / far;
                                 
    colour = vec4(vec3(depth), 1);*/
    
    //colour = vec4(1, 0, 0, 1);
}
