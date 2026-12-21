#pragma once
#include "SceneObject.h"
#include <glad/glad.h>
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include "Mesh.h"

#define ORTHOGRAPHIC_PROJECTION 0
#define PERSPECTIVE_PROJECTION 1

class Camera : public SceneObject
{
public:
	Camera();
	mat4 getProjectionMatrix();
	mat4 getViewMatrix();
	void render(Mesh &mesh);
	int projectionMode = ORTHOGRAPHIC_PROJECTION;

private:
	float near = 0.1f;
	float far = 1000;

};

