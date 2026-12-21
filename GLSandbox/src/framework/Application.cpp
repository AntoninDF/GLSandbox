#include "Application.h"

double Application::lastFrameTime = 0.0;
Application::Application() :
	window(800, 800, "My GL application")
{
	if (running)
		return;

	gladLoadGL();

	glEnable(GL_DEPTH_TEST);

	running = true;
}

void Application::terminate()
{
	if (!running)
		return;

	window.terminate();
	running = false;
}

void Application::update()
{
	if (!window.isRunning())
		terminate();
	if (!running)
		return;

	window.refresh();

	if (currentScene)
		currentScene->update();

	lastFrameTime = getTime();
	if (updateCallback)
		updateCallback();
	
	window.swapBuffers();
}

void Application::setUpdateCallback(std::function<void()> callback)
{
	updateCallback = callback;
}

double Application::getTime()
{
	return glfwGetTime();
}

double Application::getDeltaTime()
{
	return getTime() - lastFrameTime;
}

void Application::processInputs()
{
}

