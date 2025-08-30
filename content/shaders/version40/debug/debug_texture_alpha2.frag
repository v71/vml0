// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;
smooth in vec4 ColorCoord;

in vec2 TexCoord;

void main()
{

	vec4 outputColor = texture(TextureSampler, TexCoord);

//	gl_FragColor = outputColor * ColorCoord;
	gl_FragColor = outputColor;

}

