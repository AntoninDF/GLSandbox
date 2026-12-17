#pragma once
#include <glm/vec3.hpp>
using namespace glm;


struct Bounds
{
public:
	Bounds();
	Bounds(vec3 min, vec3 max);
	vec3 getSize();
	vec3 getCenter();
	vec3 getMin();
	vec3 getMax();
private:
	vec3 min = vec3(0.f), max = vec3(0.f);

};

