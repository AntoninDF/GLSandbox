#pragma once
#include <glad/glad.h>
#include <vector>
#include "../rendering/Shader.h"
#include "SceneObject.h"
#include "Vertex.h"
#include "Bounds.h"
#include "../utility/MeshParser_OBJ.h"

#define RENDER_SOLID 0x00000001
#define RENDER_WIREFRAME 0x00000010

class Mesh : public SceneObject
{
public:
	Mesh(vector<Vertex> vertices, vector<GLuint> indices, Shader shader);
	Mesh(string path);
	void draw();
	void clear();
	Bounds getBounds();
	Shader shader = Shader("default.vert", "default.frag");
	int drawMode = RENDER_SOLID;
	void prepareForDraw();

private:
	vector<Vertex> vertices;
	vector<GLuint> triangles;

	GLuint VAO = 0, VBO = 0, EBO = 0;
	Bounds bounds;

	void setupVAO();
};

