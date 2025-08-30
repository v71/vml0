// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler;
uniform float Radius;
uniform float Tx;
uniform float Ty;
uniform float A;
uniform float B;

in vec2 TexCoord;

void main()
{

	vec4 outputColor = texture(TextureSampler, TexCoord);

	float u=TexCoord.x-Tx;
	float v=TexCoord.y-Ty;
	float a=A*Radius;
	float b=B*Radius;
	float c= u*u/b/b+v*v/a/a;

	if ( c<1) gl_FragColor = outputColor;

}

