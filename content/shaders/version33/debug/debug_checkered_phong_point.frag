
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

in vec3 Ldir;
in vec3 Normal;
in vec3 Eye;
in vec3 NormalizedLdir;
in float Ldist;
in float InvKq;

in vec4 Ambient;
in vec4 Diffuse;
in vec4 Specular;
in float Shininess;

out vec4 FragColor;

uniform uint chsize;
uniform vec4 col1;
uniform vec4 col2;

in vec2 TexCoord;

void main()
{
    vec4 specular = vec4(0.0);
	float intensity = max(dot(Normal,NormalizedLdir), 0.0);
 	float attenuation=0.0f;

	if (intensity > 0.0) 
	{
        vec3 h = normalize(NormalizedLdir + Eye);
        float intSpec = max(dot(h,Normal), 0.0);
        specular = Specular * pow(intSpec, Shininess);
		attenuation= 1.0f/ (1.0f + Ldist*InvKq); 
	}

  	float fmodResult = mod(floor(chsize * TexCoord.s) + floor(chsize * TexCoord.t), 2.0);
	if (fmodResult < 1.0) FragColor = col1+max(attenuation*(intensity * Diffuse*col1 + specular),Ambient*col1);
	else FragColor = col2+max(attenuation*(intensity * Diffuse*col2 + specular),Ambient*col2);
 

}

