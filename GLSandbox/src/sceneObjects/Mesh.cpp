#include "Mesh.h"

Mesh::Mesh(vector<Vertex> vertices, vector<GLuint> indices, Shader shader)
{
	Mesh::vertices = vertices;
	Mesh::triangles = indices;
	Mesh::shader = shader;
	setupVAO();
}

Mesh::Mesh(string path)
{
	int extLoc = path.find_last_of('.', 0);
	int extLen = path.size() - extLoc;
	if (extLen <= 0)
	{
		cout <<
	}
	string ext = path.substr(extLoc + 1)
}

void Mesh::draw()
{
	//prepareForDraw();

	if (drawMode && RENDER_SOLID)
	{
		glDrawElements(GL_TRIANGLES, triangles.size(), GL_UNSIGNED_INT, NULL);
	}

	if (drawMode && RENDER_WIREFRAME)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glEnable(GL_POLYGON_OFFSET_LINE);
		glPolygonOffset(-1.0f, -1.0f);
		glDrawElements(GL_TRIANGLES, triangles.size(), GL_UNSIGNED_INT, NULL);
		glDisable(GL_POLYGON_OFFSET_LINE);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
}

void Mesh::clear()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);

	vertices.clear();
	triangles.clear();
}

Bounds Mesh::getBounds()
{
	return bounds;
}

void Mesh::prepareForDraw()
{
	glBindVertexArray(VAO);
	shader.use();

	shader.passUniform("u_MModel", transform.getMatrix());
	shader.passUniform("u_MPosition", transform.getTranslationMatrix());
	shader.passUniform("u_MRotation", transform.getRotationMatrix());
	shader.passUniform("u_MScale", transform.getScaleMatrix());
}

void Mesh::setupVAO()
{
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * triangles.size(), &triangles[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_TRUE,  sizeof(Vertex), (void*)offsetof(Vertex, color));
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, UV0));
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glEnableVertexAttribArray(2);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}