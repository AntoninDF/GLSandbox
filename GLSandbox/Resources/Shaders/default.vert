#version 330 core

layout (location = 0) in vec3 Pos;
layout (location = 1) in vec3 Norm;
layout (location = 2) in vec4 Col;
layout (location = 3) in vec2 TexCoord;

uniform mat4 u_MModel = mat4(1.f);
uniform mat4 u_MProjection = mat4(1.f);

out vec3 P;
out vec3 N;
out vec4 C;
out vec2 UV;

void main()
{
    gl_Position = u_MProjection * u_MModel * vec4(Pos.x, Pos.y, Pos.z, 1.0);
    P = Pos;
    N = Norm;
    C = Col;
    UV = TexCoord;
}