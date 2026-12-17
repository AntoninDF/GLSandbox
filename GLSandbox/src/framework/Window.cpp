#include "Window.h"
#include <iostream>
using namespace std;

Window::Window(int w, int h, string name)
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	// Window name
	char nameBuf[64];
	strncpy_s(nameBuf, &name[0], sizeof(nameBuf) - 1);
	nameBuf[sizeof(nameBuf) - 1] = '\0';
	const char* winName = nameBuf;


	window = glfwCreateWindow(w, h, winName, NULL, NULL);

	if (window == NULL) // Handle creation errors
	{
		cout << "Failed to create GLFW window" << endl;
		glfwTerminate();
		return;
	}

	// Also keep the viewport in sync:
	glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int w, int h) {
		glViewport(0, 0, w, h);
		});

	use();
}

void Window::fill(float r, float g, float b, float a)
{
	glClearColor(r, g, b, a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::fill(float grayscale, float a)
{
	fill(grayscale, grayscale, grayscale, a);
}

void Window::swapBuffers()
{
	glfwSwapBuffers(window);
}

bool Window::isRunning()
{
	return !glfwWindowShouldClose(window);
}

void Window::refresh()
{
	glfwPollEvents();
}

void Window::use()
{
	glfwMakeContextCurrent(window);
}

void Window::terminate()
{
	glfwDestroyWindow(window);
	glfwTerminate();
}

