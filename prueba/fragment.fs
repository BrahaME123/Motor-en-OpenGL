#version 330 core

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

uniform sampler2D diffuseMap;
uniform vec3 lightColor;
uniform vec3 lightDir;

out vec4 FragColor;

void main()
{
    //Ambient
    float ambientStrength = 0.9;
    vec3 ambient = ambientStrength * lightColor;
    
    //Diffuse
    vec3 norm = normalize(Normal);
    vec3 light = normalize(-lightDir);
    float diff = max(dot(norm, light), 0.0);
    vec3 diffuse = diff * lightColor;

    //Texture
    vec3 texColor = texture(diffuseMap, TexCoord).rgb;

    vec3 result = (ambient + diffuse) * texColor;


    FragColor = vec4(result,1.0);
}