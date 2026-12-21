#include "Camera.h"

Camera::Camera()
{
    transform.scale = vec3(3.f, 3.f, 1000.f);
}

mat4 Camera::getProjectionMatrix()
{
    if (projectionMode == ORTHOGRAPHIC_PROJECTION)
    {
        float n = near, f = far;
        float l = transform.position.x - transform.scale.x / 2;
        float r = transform.position.x + transform.scale.x / 2;
        float b = transform.position.y - transform.scale.y / 2;
        float t = transform.position.y + transform.scale.y / 2;

        // Scaling matrix
        mat4 S = mat4(
            2/(r-l), 0, 0, 0,
            0, 2/(t-b), 0, 0,
            0, 0, 2/(f-n), 0,
            0, 0, 0, 1
        );
        
        // Translation matrix
        mat4 T = mat4(
            1, 0, 0, -(l + r)/2,
            0, 1, 0, -(t + b)/2,
            0, 0, 1, -(f + n)/2,
            0, 0, 0, 1
        );
        return glm::ortho(l, r, b, t) * getViewMatrix();
    }
    if (projectionMode == PERSPECTIVE_PROJECTION)
    {
        float n = near, f = far;
        return glm::perspective(2.f, 1.f, n, f) * getViewMatrix();
    }
    return mat4(1.f);
}

mat4 Camera::getViewMatrix()
{
    return transform.getRotationMatrix() * transform.getTranslationMatrix();
}



void Camera::render(Mesh& mesh)
{
    mesh.prepareForDraw();
    GLuint loc = glGetUniformLocation(mesh.shader->program, "u_MProjection");
    glUniformMatrix4fv(loc, 1, GL_FALSE, &getProjectionMatrix()[0][0]);
    mesh.draw();
}
