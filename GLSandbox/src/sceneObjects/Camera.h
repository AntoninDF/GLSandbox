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
	mat4 getProjectionMatrix(int projectionMode);
	mat4 getViewMatrix();
	void render(Mesh &mesh);
	void setProjectionMode(int mode);
	int getProjectionMode();
	void update() override;

	bool allowTween = true;

private:
	mat4 getPerspectiveMatrix();
	mat4 getOrthographicMatrix();
	int projectionMode = ORTHOGRAPHIC_PROJECTION;
	float near = 0.1f;
	float far = 1000;
	float projectionMatrixLerp = 1.0f;
	float orthoScalingSpeed = 5.f;
};

