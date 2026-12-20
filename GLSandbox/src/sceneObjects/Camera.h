#pragma once
#include "SceneObject.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Mesh.h"

#define ORTHOGRAPHIC_PROJECTION 0
#define PERSPECTIVE_PROJECTION 1

class Camera : public SceneObject
{
public:
	Camera();
	mat4 getMatrix();
	void update(GLFWwindow& win);
	void render(Mesh &mesh);
	int projectionMode = ORTHOGRAPHIC_PROJECTION;

private:
	void processInputs(GLFWwindow& win);
	float near = 0.1f;
	float far = 1000;

};

