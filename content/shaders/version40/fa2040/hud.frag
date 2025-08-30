// simple texture fragment debug shader

#version 400

// sets precision

//precision highp float;

uniform sampler2D TextureSampler1;
uniform sampler2D TextureSampler2;

uniform float Angle;

in vec2 TexCoord;


void main()
{

	vec2 pos = TexCoord.xy-vec2(0.5,0.5);
	
	vec4 outputColor=vec4(0,0,0,1);
	
	//float angle = degrees(atan(-pos.x, -pos.y)) + 180.0; // angle clockwise from the top
		
	float angle = (atan(-pos.x, -pos.y)) + 3.141592365f; // angle clockwise from the top
			
	if ( angle>Angle)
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

