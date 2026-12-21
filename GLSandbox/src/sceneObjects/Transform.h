#pragma once
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/ext/matrix_transform.hpp>

using namespace glm;
class Transform
{
public :
	void setPosition(vec3 value);
	void setRotation(vec3 eulerAngles);
	void setRotation(quat quaternion);
	void setScale(vec3 value);
	void addPosition(vec3 value);
	void addRotation(vec3 eulerAngles);
	void addScale(vec3 value);
	mat4 getMatrix(bool inheritFromParents = true);
	mat4 getTranslationMatrix(bool inheritFromParents = true);
	mat4 getRotationMatrix(bool inheritFromParents = true);
	mat4 getScaleMatrix(bool inheritFromParents = true);
	vec3 getForwardVector();
	vec3 getRightVector();
	vec3 getUpVector();

	vec3 position = vec3(0.f);
	quat rotation = quat(1.f, 0.f, 0.f, 0.f);
	vec3 scale = vec3(1.f, 1.f, 1.f);


	Transform* parent = nullptr;
};

