#pragma once
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>

using namespace glm;

#define CHAR_UP GLFW_KEY_W
#define CHAR_LEFT GLFW_KEY_A
#define CHAR_DOWN GLFW_KEY_S
#define CHAR_RIGHT GLFW_KEY_D
#define CHAR_BOTTOM GLFW_KEY_Q
#define CHAR_TOP GLFW_KEY_E

// Keyboard's right-side key pad
#define PAD_UP GLFW_KEY_UP
#define PAD_LEFT GLFW_KEY_LEFT
#define PAD_DOWN GLFW_KEY_DOWN
#define PAD_RIGHT GLFW_KEY_RIGHT
#define PAD_0 GLFW_KEY_KP_0
#define PAD_1 GLFW_KEY_KP_1
#define PAD_2 GLFW_KEY_KP_2
#define PAD_3 GLFW_KEY_KP_3
#define PAD_4 GLFW_KEY_KP_4
#define PAD_5 GLFW_KEY_KP_5
#define PAD_6 GLFW_KEY_KP_6
#define PAD_7 GLFW_KEY_KP_7
#define PAD_8 GLFW_KEY_KP_8
#define PAD_9 GLFW_KEY_KP_9

#define LSHIFT GLFW_KEY_LEFT_SHIFT
#define SPACE GLFW_KEY_SPACE

// Mouse
#define MOUSE_LEFT GLFW_MOUSE_BUTTON_LEFT
#define MOUSE_RIGHT GLFW_MOUSE_BUTTON_RIGHT
#define MOUSE_MIDDLE GLFW_MOUSE_BUTTON_MIDDLE

// Provides a level of abstraction to detect inputs without needing to directly call GLFW's functions 
class Inputs
{
public:
	static GLFWwindow* win;

	static vec2 mousePos();
	static bool isPressed(int key);
	static bool isPressed(int key1, int key2);
	template <size_t N>
	static bool anyPressed(const int (*keys)[N])
	{
		for (size_t i = 0; i < N; i++)
		{
			if (isPressed((*keys)[i])) return true;
		}
		return false;
	}
};