#version 330 core

out vec4 fragColor;
uniform vec4 u_baseColor;

void main()
{
	fragColor = u_baseColor;
}