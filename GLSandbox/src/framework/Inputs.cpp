#include "Inputs.h"

GLFWwindow* Inputs::win = nullptr;
vec2 Inputs::mousePos()
{
    double x, y;
    glfwGetCursorPos(win, &x, &y);
    return vec2(x, y);
}
bool Inputs::isPressed(int key)
{
    if (key == MOUSE_LEFT || key == MOUSE_RIGHT || key == MOUSE_MIDDLE)
    {
        return (glfwGetMouseButton(win, key) == GLFW_PRESS);
    }
    return (glfwGetKey(win, key) == GLFW_PRESS);
}

bool Inputs::isPressed(int key1, int key2)
{
    return isPressed(key1) || isPressed(key2);
}
