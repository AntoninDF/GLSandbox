#pragma once
#include "Window.h"
#include <functional>
#include "Scene.h"

class Application
{
public:
	Application();
	void terminate();
	void update();

	void setUpdateCallback(std::function<void()> callback);
	static double getTime();
	static double getDeltaTime();
	double getFrame();

	bool running = false;
	Scene* currentScene = nullptr;
	Window window;

private:
	void processInputs();
	std::function<void()> updateCallback;
	static double lastFrameTime;
};

