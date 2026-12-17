#pragma once
#include <glad/glad.h>
#include <string>
#include <vector>
#include <glm/mat4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include "../utility/TextUtils.h"

using namespace std;
using namespace glm;

class Shader
{
public:
	Shader(string vertexShaderFile, string fragmentShaderFile);
	static Shader* getDefault();
	void loadVert(string& file);
	void loadFrag(string& file);
	void compile(); // called "compile" for convenience. Actually is "Link".
	void loadVertFrag(string& vertexShaderFile, string& fragmentShaderFile);
	void use();
	void clear();

	void passUniform(const char* name, const vector<float> value);
	void passUniform(const char* name, mat4x4 value);

	bool logStatus = false;
	GLuint program = 0;

private:
	GLuint vert = 0, frag = 0;

	bool isCompiled(GLuint shader);
	bool isReadyForLinking();
	bool isReadyForUse();
	void clearShaderSource();
	string loadShaderSource(string file);
};

