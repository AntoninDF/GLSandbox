#include "Transform.h"

void Transform::setPosition(vec3 value)
{
    position = value;
}

void Transform::setRotation(vec3 eulerAngles)
{
    rotation = quat(eulerAngles);
}
void Transform::setRotation(quat quaternion)
{
    rotation = quaternion;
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
    // Apply y rotation in world space, and apply x and z in local space to avoid weird accumulations of rotations
    rotation = quat(vec3(eulerAngles.x, 0.f, eulerAngles.z)) * rotation * quat(vec3(0.f, eulerAngles.y, 0.f));
}

void Transform::addScale(vec3 value)
{
    scale += value;
}

// Combine every matrix together for them to be applied to meshes
mat4 Transform::getMatrix()
{
    return getTranslationMatrix() * getRotationMatrix() * getScaleMatrix();;
}

mat4 Transform::getTranslationMatrix()
{
    // We invert X, Y and Z because we don't actually move the camera, but the world relative to it.
    // We flip Z again (so it stays positive) because we're LHS and not RHS (Z forward, not minus-Z forward like OpenGL)
    // (This engine is LHS because I like it best, just a matter of opinion I guess)
    return glm::translate(  mat4(-1.f, 0.f, 0.f, 0.f,
                                 0.f, -1.f, 0.f, 0.f,
                                 0.f, 0.f, 1.f, 0.f,
                                 0.f, 0.f, 0.f, 1.f), position);
}

mat4 Transform::getRotationMatrix()
{
    return mat4_cast(rotation); // Simply return the quaternion cast to a matrix
}

mat4 Transform::getScaleMatrix()
{
    return glm::scale(mat4(1.f), scale);
}

vec3 Transform::getForwardVector()
{
    return vec3(getRotationMatrix() * vec4(0.f, 0.f, 1.f, 0.f));
}

vec3 Transform::getRightVector()
{   // The right vector is computed based on the forward vector to make sure they are orthogonal, and have a correct up-vector
    return normalize(cross(-getForwardVector(), vec3(0.f, 1.f, 0.f))); // We take the negative forward vector because our engine is LHS but cross products are RHS
}

vec3 Transform::getUpVector()
{
    return normalize(cross(-getRightVector(), getForwardVector())); // We take the negative right vector because our engine is LHS but cross products are RHS
}
