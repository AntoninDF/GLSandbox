#pragma once
#include <glad/glad.h>
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <string>
using namespace std;

class Window
{
public:
	Window(int width, int height, string name);
	void fill(float r, float g, float b, float a = 1.0f);
	void fill(float grayscale, float a = 1.0f);
	void swapBuffers();
	bool isRunning();
	void refresh();
	void use();
	void terminate();
	
	operator GLFWwindow* () const { return window; }
private:
	GLFWwindow* window;
};

