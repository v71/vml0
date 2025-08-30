// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler1;
uniform sampler2D TextureSampler2;

uniform float Bar;

in vec2 TexCoord;


void main()
{
	vec2 pos = TexCoord.xy;
	
	vec4 outputColor=vec4(0,0,0,1);
	
	if ( pos.x<Bar)
	{
		
		outputColor = texture(TextureSampler1, TexCoord);

		if(outputColor.a <= 0) 
	 		discard;

	}
	else
	{
		outputColor = texture(TextureSampler2, TexCoord);
			
		if(outputColor.a <= 0) 
	 		discard;

	}

	gl_FragColor = outputColor;

}

