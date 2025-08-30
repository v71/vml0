#version 330 core

layout (location = 0) in vec4 VertexPosition;
layout (location = 1) in vec3 VertexNormal;
layout (location = 2) in vec4 VertexColorCoord;
layout (location = 3) in vec2 VertexTexCoord;

out VS_OUT 
{
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} vs_out;

uniform struct DirectionalLightStruct
{
	vec4 ambient;
	vec4 diffuse;
	vec4 specular;
	vec4 direction;
	vec4 cameraspacedirection;
	float power;
} DirectionalLight;

uniform struct MaterialStruct
{
	vec4 ambient;
	vec4 diffuse;
	vec4 specular;
	float shininess;
} Material;

uniform mat4 ViewMatrix;
uniform mat3 NormalMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ModelViewMatrix;
uniform mat4 ProjectionMatrix;
uniform mat4 ModelViewProjectionMatrix;

uniform mat4 lightSpaceMatrix;

void main()
{
    vs_out.Normal = normalize(NormalMatrix * VertexNormal);
    vs_out.FragPos = vec3(ModelMatrix * VertexPosition);
	vs_out.TexCoords = VertexTexCoord;
    vs_out.FragPosLightSpace = lightSpaceMatrix * vec4(vs_out.FragPos, 1.0);
    gl_Position = ModelViewProjectionMatrix * VertexPosition;
}

/*

out vec3 Normal;
out vec3 Eye;
out vec3 Ldir;

out vec4 Ambient;
out vec4 Diffuse;
out vec4 Specular;
out float Shininess;

void main()
{
		
	Normal = normalize(NormalMatrix * VertexNormal);							 
	Eye = normalize( vec3 ( -ModelViewMatrix * VertexPosition ) );
	Ldir=DirectionalLight.cameraspacedirection.xyz;
    gl_Position   = ModelViewProjectionMatrix * VertexPosition;		 

	Ambient=DirectionalLight.ambient*Material.ambient*DirectionalLight.power;
	Diffuse=DirectionalLight.diffuse*Material.diffuse*DirectionalLight.power;
	Specular=DirectionalLight.specular*Material.specular;
	Shininess=Material.shininess;

}



*/