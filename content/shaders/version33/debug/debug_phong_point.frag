
// phong_dir.frag
//
// Phong fragment shader for a single directional light source. All lighting
// calculations are performed in eye space. In eye space the origin is the
// camera's position. Performing all lighting in eye space means that we don't
// require the application to pass in the camera's position each time it uses
// this shader.

#version 330

// Precision qualifiers are added for code portability with OpenGL ES, not for
// functionality. According to the GLSL 1.30 and later specs: the same object
// declared in different shaders that are linked together must have the same
// precision qualification. This applies to inputs, outputs, uniforms, and
// globals.

precision highp float;

// Fragment shader input variable declarations must exactly match the vertex
// shader's output variable declarations. The output of the vertex shader and
// the input of the fragment shader form an interface. For this interface,
// vertex shader output variables and fragment shader input variables of the
// same name must match in type and qualification (other than out matching to in).

in vec3 Normal;
in vec3 Eye;
in vec3 Ldir;
in float InvKq;

in vec4 Ambient;
in vec4 Diffuse;
in vec4 Specular;
in float Shininess;

out vec4 FragColor;

void main()
{
	 // set the specular term to black
	
    vec4 specular = vec4(0.0);

	// normalize input vectors

	vec3 n = normalize(Normal);
    vec3 l = normalize(Ldir);
    vec3 e = normalize(Eye);

    float intensity = max(dot(n,l), 0.0);

 	float attenuation=0.0f;
  
    if (intensity > 0.0) 
	{
        vec3 h = normalize(l + e);
        float intSpec = max(dot(h,n), 0.0);
        specular = Specular * pow(intSpec, Shininess);
		vec3 fpos=Ldir+Eye;
		float Ldist=dot(fpos,fpos);
		attenuation= 1.0f/ (1.0f + Ldist*InvKq); 
    }
     
    FragColor = max( attenuation*(intensity * Diffuse + specular ), Ambient);

/*
    vec4 specular = vec4(0.0);
	vec3 normalizedNormal=normalize(Normal);
	float intensity = max(dot(normalizedNormal,NormalizedLdir), 0.0);
 	float attenuation=0.0f;
	
	if (intensity > 0.0) 
	{
        vec3 h = normalize(NormalizedLdir + Eye);
        float intSpec = max(dot(h,normalizedNormal), 0.0);
        specular = Specular * pow(intSpec, Shininess);
		attenuation= 1.0f/ (1.0f + Ldist*InvKq); 
	}
 
    FragColor = max(attenuation*(intensity * Diffuse + specular),Ambient);
	*/
}

