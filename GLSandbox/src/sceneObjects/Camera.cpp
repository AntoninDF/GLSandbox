#include "Camera.h"
#include "../framework/Application.h"
#include "../framework/Inputs.h"

Camera::Camera()
{
    transform.scale = vec3(10.f, 10.f, 1000.f);
}

mat4 Camera::getProjectionMatrix(int projectionMode)
{
    if (!allowTween)
        return projectionMode == ORTHOGRAPHIC_PROJECTION ? getOrthographicMatrix() : getPerspectiveMatrix();

    mat4 matA = projectionMode != ORTHOGRAPHIC_PROJECTION ? getOrthographicMatrix() : getPerspectiveMatrix();
    mat4 matB = projectionMode == ORTHOGRAPHIC_PROJECTION ? getOrthographicMatrix() : getPerspectiveMatrix();
    float t = projectionMatrixLerp;
    return matA * (1.0f - t) + matB * t;
}

mat4 Camera::getViewMatrix()
{
    mat4 axisFlip = glm::scale(mat4(1.f), vec3(-1.f, -1.f, 1.f));
    return transform.getRotationMatrix() * axisFlip * transform.getTranslationMatrix();
}



void Camera::render(Mesh& mesh)
{
    mesh.prepareForDraw();
    GLuint loc = glGetUniformLocation(mesh.shader->program, "u_MProjection");
    glUniformMatrix4fv(loc, 1, GL_FALSE, &getProjectionMatrix(projectionMode)[0][0]);
    mesh.draw();
}

void Camera::setProjectionMode(int mode)
{
    if (mode == projectionMode) return;
    projectionMode = mode;
    projectionMatrixLerp = 0.0f;
}

int Camera::getProjectionMode()
{
    return projectionMode;
}

void Camera::update()
{
    projectionMatrixLerp += Application::getDeltaTime() * 1.f;
    projectionMatrixLerp = glm::clamp(projectionMatrixLerp, 0.0f, 1.0f);

    // Enable switching between perspective and orthographic projection
    if (Inputs::isPressed(MOUSE_RIGHT) && projectionMatrixLerp > 0.9f)
    {
        setProjectionMode(getProjectionMode() == ORTHOGRAPHIC_PROJECTION ? PERSPECTIVE_PROJECTION : ORTHOGRAPHIC_PROJECTION);
    }
    float sd = orthoScalingSpeed * Application::getDeltaTime(); // scale delta
    if (Inputs::isPressed(PAD_UP))
        transform.scale -= vec3(sd, sd, 0.0f);
    if (Inputs::isPressed(PAD_DOWN))
        transform.scale += vec3(sd, sd, 0.0f);
}

mat4 Camera::getPerspectiveMatrix()
{
    float n = near, f = far;
    return glm::perspective(2.f, 1.f, n, f) * getViewMatrix();
}

mat4 Camera::getOrthographicMatrix()
{
    float n = near, f = far;
    float l = transform.position.x - transform.scale.x / 2;
    float r = transform.position.x + transform.scale.x / 2;
    float b = transform.position.y - transform.scale.y / 2;
    float t = transform.position.y + transform.scale.y / 2;

    return glm::ortho(l, r, b, t, n, f) * getViewMatrix();

    // What I tried to implement before realizing the method already existed :
    // Scaling matrix
    mat4 S = mat4(
        2 / (r - l), 0, 0, 0,
        0, 2 / (t - b), 0, 0,
        0, 0, 2 / (f - n), 0,
        0, 0, 0, 1
    );

    // Translation matrix
    mat4 T = mat4(
        1, 0, 0, -(l + r) / 2,
        0, 1, 0, -(t + b) / 2,
        0, 0, 1, -(f + n) / 2,
        0, 0, 0, 1
    );
}
