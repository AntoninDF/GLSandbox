#include "Transform.h"

void Transform::setPosition(vec3 value)
{
    position = value;
}

void Transform::setRotation(vec3 eulerAngles)
{
    rotation = eulerAngles;
}

void Transform::setScale(vec3 value)
{
    scale = value;
}
void Transform::addPosition(vec3 value)
{
    position = position + value;

}

void Transform::addRotation(vec3 eulerAngles)
{
    rotation += eulerAngles;
}

void Transform::addScale(vec3 value)
{
    scale += value;
}

mat4 Transform::getMatrix()
{
    return getTranslationMatrix() * getRotationMatrix() * getScaleMatrix();;
}

mat4 Transform::getTranslationMatrix()
{
    return glm::translate(mat4(1.f), position);
}

mat4 Transform::getRotationMatrix()
{
    mat4 out(1.f);
    out = glm::rotate(out, rotation.z, vec3(0.f, 0.f, 1.f)); // Apply roll
    out = glm::rotate(out, rotation.y, vec3(0.f, 1.f, 0.f)); // Apply pitch
    out = glm::rotate(out, rotation.x, vec3(1.f, 0.f, 0.f)); // Apply yaw

    return out;
}

mat4 Transform::getScaleMatrix()
{
    return glm::scale(mat4(1.f), scale);
}
