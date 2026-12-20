#include "Camera.h"

Camera::Camera()
{
    transform.scale = vec3(3.f, 3.f, 1000.f);
}

mat4 Camera::getMatrix()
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
        return glm::ortho(l, r, b, t) * transform.getRotationMatrix();
    }
    if (projectionMode == PERSPECTIVE_PROJECTION)
    {
        float n = near, f = far;
        return glm::perspective(60.f, 1.f, n, f) * transform.getTranslationMatrix() * transform.getRotationMatrix();
    }
    return mat4(1.f);
}

void Camera::update(GLFWwindow& win)
{
    processInputs(win);
}

void Camera::render(Mesh& mesh)
{
    mesh.prepareForDraw();
    GLuint loc = glGetUniformLocation(mesh.shader->program, "u_MProjection");
    glUniformMatrix4fv(loc, 1, GL_FALSE, &getMatrix()[0][0]);
    mesh.draw();
}

void Camera::processInputs(GLFWwindow& win)
{
    float rotationSpeed = 0.02f;
    if (glfwGetKey(&win, GLFW_KEY_UP) == GLFW_PRESS)
        transform.addRotation(vec3(rotationSpeed, 0., 0.));
    if (glfwGetKey(&win, GLFW_KEY_DOWN) == GLFW_PRESS)
        transform.addRotation(vec3(-rotationSpeed, 0., 0.));
    if (glfwGetKey(&win, GLFW_KEY_LEFT) == GLFW_PRESS)
        transform.addRotation(vec3(0., rotationSpeed, 0.));
    if (glfwGetKey(&win, GLFW_KEY_RIGHT) == GLFW_PRESS)
        transform.addRotation(vec3(0., -rotationSpeed, 0.));
        
    float movementSpeed = 0.02f;
    if (glfwGetKey(&win, GLFW_KEY_D) == GLFW_PRESS) // D
        transform.addPosition(vec3(movementSpeed, 0., 0.));
    if (glfwGetKey(&win, GLFW_KEY_A) == GLFW_PRESS) // Q
        transform.addPosition(vec3(-movementSpeed, 0., 0.));
    if (glfwGetKey(&win, GLFW_KEY_Q) == GLFW_PRESS) // A
        transform.addPosition(vec3(0., movementSpeed, 0.));
    if (glfwGetKey(&win, GLFW_KEY_E) == GLFW_PRESS) // E
        transform.addPosition(vec3(0., -movementSpeed, 0.));

    float scaleSpeed = 0.02f;
    if (glfwGetKey(&win, GLFW_KEY_W) == GLFW_PRESS) // Z
        transform.addScale(vec3(-scaleSpeed, -scaleSpeed, 0.));
    if (glfwGetKey(&win, GLFW_KEY_S) == GLFW_PRESS) // S
        transform.addScale(vec3(scaleSpeed, scaleSpeed, 0.));

        
}
