// simple texture fragment debug shader

#version 330

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;

out vec4 outputColor;

in vec2 TexCoord;

void main()
{
	outputColor = texture(TextureSampler, TexCoord);
}

