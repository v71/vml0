#version 330

// sets precision

//precision highp float;

smooth in vec4 fragColor;

out vec4 outputColor;

void main()
{
	outputColor = fragColor;
}