// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;

out vec4 FragColor;

in vec2 TexCoord;

in vec3 Ldir;
in vec3 Normal;
in vec3 Eye;

in vec4 Ambient;
in vec4 Diffuse;
in vec4 Specular;
in float Shininess;

void main()
{

	vec4 spec = vec4(0.0);

    // normalize both input vectors

    float intensity = max(dot(Normal,Ldir), 0.0);
 
    // if the vertex is lit compute the specular color
    
	if (intensity > 0.0) 
	{
        // compute the half vector

	    vec3 h = normalize(Ldir + Eye);  
    
	    // compute the specular term into spec
    
	    float intSpec = max(dot(h,Normal), 0.0);
    
	    spec = Specular * pow(intSpec,Shininess);
    }

    FragColor = max(intensity *  Diffuse + spec, Ambient)*texture(TextureSampler, TexCoord);
	
}


