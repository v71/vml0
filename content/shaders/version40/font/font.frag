// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;
uniform vec4 TextColor;

out vec4 outputColor;

in vec2 TexCoord;

void main()
{
	outputColor = vec4(TextColor.rgb, texture(TextureSampler, TexCoord).r);
}
