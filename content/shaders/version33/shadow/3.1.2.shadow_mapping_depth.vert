#version 330 core
layout (location = 0) in vec4 aPos;

// this is the matrix product of  lightSpaceMatrix * model

uniform mat4 LightSpaceModelMatrix;

void main()
{
    gl_Position = LightSpaceModelMatrix * aPos;
}