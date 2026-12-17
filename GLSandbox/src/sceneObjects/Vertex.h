#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
using namespace glm;

struct Vertex
{
	vec3 position;
	vec3 normal;
	vec4 color;
	vec2 UV0;
};

