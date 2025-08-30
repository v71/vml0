// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;


in vec2 TexCoord;
in vec2 ColorId;


void main()
{

	vec4 outputColor = texture(TextureSampler, TexCoord);
	gl_FragColor = outputColor * vec4(1.0, 1.0 , 1.0, ColorId.x);

}

