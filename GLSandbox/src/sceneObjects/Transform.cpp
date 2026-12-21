#include "Transform.h"

// SETTERS
void Transform::setPosition(vec3 value) {position = value;}
void Transform::setRotation(vec3 eulerAngles) {rotation = quat(eulerAngles);}
void Transform::setRotation(quat quaternion) {rotation = quaternion;}
void Transform::setScale(vec3 value) {scale = value;}

// OFFSETTERS
void Transform::addPosition(vec3 value) {position = position + value;}
void Transform::addRotation(vec3 eulerAngles) {
    // Apply y rotation in world space, and apply x and z in local space to avoid weird accumulations of rotations
    rotation =  rotation * 
                quat(vec3(0.f, eulerAngles.y, 0.f)) *
                quat(vec3(eulerAngles.x, 0.f, 0.f)) * 
                quat(vec3(0.f, 0.f, eulerAngles.z))
        ;
}

void Transform::addScale(vec3 value)
{
    scale += value;
}

// Combine every matrix together for them to be applied to meshes
mat4 Transform::getMatrix(bool inheritFromParents)
{
    mat4 out = getTranslationMatrix() * getRotationMatrix() * getScaleMatrix();
    return (inheritFromParents && parent) ? parent->getMatrix() * out : out;
}

mat4 Transform::getTranslationMatrix(bool b)
{
    // We invert X, Y and Z because we don't actually move the camera, but the world relative to it.
    // We flip Z again (so it stays positive) because we're LHS and not RHS (Z forward, not minus-Z forward like OpenGL)
    // (This engine is LHS because I like it best, just a matter of opinion I guess)
    auto out = glm::translate(mat4(1.f), position);
    return (b && parent) ? parent->getTranslationMatrix() * out : out;
}

mat4 Transform::getRotationMatrix(bool b)
{
    auto out = mat4_cast(rotation); // Simply return the quaternion cast to a matrix
    return (b && parent) ? parent->getRotationMatrix() * out : out;
}

mat4 Transform::getScaleMatrix(bool b)
{
    auto out = glm::scale(mat4(1.f), scale);
    return (b && parent) ? parent->getScaleMatrix() * out : out;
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
