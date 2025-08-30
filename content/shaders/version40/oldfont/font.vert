#version 400

// layout locations

layout (location = 0) in vec4 VertexPosition;
layout (location = 1) in vec3 VertexNormal;			// not used in this shader
layout (location = 2) in vec4 VertexColorCoord;		// not used in this shader
layout (location = 3) in vec2 VertexTexCoord;		

// set precision

precision highp float;

uniform mat4 ProjectionMatrix;				// not used in this shader
uniform mat4 ViewMatrix;					// not used in this shader
uniform mat4 ModelMatrix;					// not used in this shader
uniform mat3 NormalMatrix;					// not used in this shader
uniform mat4 ModelViewMatrix;				// not used in this shader
uniform mat4 ModelViewProjectionMatrix;

out vec2 TexCoord;

void main()
{
    gl_Position = ModelViewProjectionMatrix * VertexPosition;
    TexCoord = VertexTexCoord;
}
