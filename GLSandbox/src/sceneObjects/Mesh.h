#pragma once
#include <glad/glad.h>
#include <vector>
#include "../rendering/Shader.h"
#include "SceneObject.h"
#include "Vertex.h"
#include "Bounds.h"

#define RENDER_SOLID 0x00000001
#define RENDER_WIREFRAME 0x00000010

class Mesh : public SceneObject
{
public:
	Mesh();
	Mesh(vector<Vertex> vertices, vector<GLuint> indices, Shader* shader);
	Mesh(string path);
	void draw();
	void clear();
	Bounds getBounds();
	Shader* shader = Shader::defaultShader;
	int drawMode = RENDER_SOLID;
	void prepareForDraw();

private:
	vector<Vertex> vertices = {Vertex(vec3(0.f, 0.f, 0.f))};
	vector<GLuint> triangles = {0,0,0};

	GLuint VAO = 0, VBO = 0, EBO = 0;
	Bounds bounds;

	void setupVAO();
};

