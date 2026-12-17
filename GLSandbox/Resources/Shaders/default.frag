#version 330 core
#include "Lighting/lighting_lib.glsl"

out vec4 fragColor;

uniform vec4 u_Color;
uniform mat4 u_MRotation = mat4(1.f);

in vec3 P;
in vec3 N;
in vec4 C;
in vec2 UV;

void main()
{
    //fragColor = vec4(P.x + 0.5f, P.y + 0.5f, P.z + 0.5f, 1.0);
    fragColor = vec4(N, 1.f);
    fragColor = vec4(phong(normalize(vec3(1., 1., -1.)), vec3(0., 0., 1.), normalize((u_MRotation * vec4(N, 0.)).xyz), C.xyz, vec3(0.), 10), 1.0f);
}