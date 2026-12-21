#pragma once
#include "SceneObject.h"
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>

class Controller : public SceneObject
{
public:
	void update() override;
	bool isDirty = false;

	float movementSpeed = 1.2f;
	float rotationSpeed = 1.f;
	float speedSmoothing = 0.2f;

	bool enableMovement = true;
	bool enableRotation_keyPad = false;
	bool enableRotation_mouse = true;

private:
	void processInputs();		
	void updateSpeedMultiplier();
	float getSpeedMultiplier();

	// Mouse rotation
	vec2 beginDragPos = vec2(0.f);
	quat beginDragRot = quat();
	bool mouseHeld = false;

	// Tweening
	float tweenSpeedMultiplier = 1.f;
	float sprintSpeedMultiplier = 1.f;
	vec3 velocity = vec3(0.f);
	vec3 angularVelocity = vec3(0.f);
	float damping = 1.f;
};