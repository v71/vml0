#version 330

// sets precision

//precision highp float;

uniform sampler2D TextureSampler0;

uniform vec4 Color;

in vec2 TexCoord;

out vec4 FragColor;

void main()
{

    vec4 redchannel = texture( TextureSampler0, TexCoord.st );
	
	FragColor = vec4(1, 1, 1, redchannel ) * Color;

}
