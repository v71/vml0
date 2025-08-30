
// simple texture debug shader

#version 330

// layout locations

layout (location = 0) in vec4 VertexPosition;
layout (location = 1) in vec3 VertexNormal;			
layout (location = 2) in vec4 VertexColorCoord;		// not used in this shader
layout (location = 3) in vec2 VertexTexCoord;		

// sets precision

//precision highp float;

// uniforms

uniform mat4 ViewMatrix;
uniform mat3 NormalMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ModelViewMatrix;
uniform mat4 ProjectionMatrix;
uniform mat4 ModelViewProjectionMatrix;

uniform struct DirectionalLightStruct
{
	vec4 ambient;
	vec4 diffuse;
	vec4 specular;
	vec4 direction;
	vec4 cameraspacedirection;
	float power;
} DirectionalLight;

out vec2 TexCoord;

out vec3 Normal;
out vec3 Eye;
out vec3 Ldir;

out vec4 Ambient;
out vec4 Diffuse;
out vec4 Specular;
out float Shininess;

// vertex shader

void main()
{
	Normal = normalize(NormalMatrix * VertexNormal);							 
	Eye = normalize( vec3 ( -ModelViewMatrix * VertexPosition ) );
	Ldir=DirectionalLight.cameraspacedirection.xyz;

	gl_Position = ModelViewProjectionMatrix*VertexPosition;
	TexCoord = vec2(VertexTexCoord.x, VertexTexCoord.y);

	Ambient=DirectionalLight.ambient*DirectionalLight.power;
	Diffuse=DirectionalLight.diffuse*DirectionalLight.power;
	Specular=DirectionalLight.specular;
	Shininess=0.5f;

}

