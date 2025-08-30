// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;
uniform float Du,Dv;
uniform vec2 TileOffset;

in vec2 TexCoord;

void main()
{
	vec2 FragTexCoord;
	FragTexCoord.x=TexCoord.x*Du+Du*TileOffset.x;
	FragTexCoord.y=TexCoord.y*Dv+Dv*TileOffset.y;
	vec4 outputColor = texture(TextureSampler,  FragTexCoord);
//	if ( outputColor.x==0 && outputColor.y==0 && outputColor.z==0)
//		discard;

	gl_FragColor = outputColor;
}

