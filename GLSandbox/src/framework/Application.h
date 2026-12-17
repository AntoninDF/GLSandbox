#pragma once
#include "Window.h"
#include <functional>

class Application
{
public:
	Application();
	void terminate();
	void update();

	void setUpdateCallback(std::function<void()> callback);
	double getTime();
	double getFrame();

	bool running = false;
	Window window;

private:
	void processInputs();
	std::function<void()> updateCallback;
};

