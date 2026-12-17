#include "Bounds.h"

Bounds::Bounds() : Bounds(vec3(0.f), vec3(0.f)){}

Bounds::Bounds(vec3 min, vec3 max)
{
    Bounds::min = min;
    Bounds::max = max;
}

vec3 Bounds::getSize()
{
    return max - min;
}

vec3 Bounds::getCenter()
{
    return getSize() / vec3(2) + min ;
}

vec3 Bounds::getMin()
{
    return min;
}

vec3 Bounds::getMax()
{
    return max;
}
