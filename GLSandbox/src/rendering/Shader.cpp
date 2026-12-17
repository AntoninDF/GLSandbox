#include "Shader.h"
#include <iostream>
#include <filesystem>

Shader::Shader(string v, string f)
{
	loadVertFrag(v, f);
}

Shader* Shader::getDefault()
{
	static Shader shader("Resources/Shaders/default.vert", "Resources/Shaders/default.frag");
	return &shader;
}

void Shader::loadVert(string& file)
{
	string source = loadShaderSource(file);
	const char* pSource = source.c_str();

	vert = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vert, 1, &pSource, NULL);
	glCompileShader(vert);
}

void Shader::loadFrag(string& file)
{
	string source = loadShaderSource(file);
	const char* pSource = source.c_str();

	frag = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(frag, 1, &pSource, NULL);
	glCompileShader(frag);
	
}

void Shader::compile()
{
	if (!isReadyForLinking())
	{
		if (logStatus)
			cout << "Could not compile shader program " << program << ". Make sure it's vertex and fragment shaders are loaded." << endl;
		return;
	}

	program = glCreateProgram();
	glAttachShader(program, vert);
	glAttachShader(program, frag);
	glLinkProgram(program);
	clearShaderSource();

	if (logStatus)
		cout << "Shader program " << program << " compiled successfully." << endl;
}

void Shader::loadVertFrag(string& v, string& f)
{
	loadVert(v);
	loadFrag(f);
	compile();
}

void Shader::use()
{
	if (!isReadyForUse())
		return;
	glUseProgram(program);
}

void Shader::clear()
{
	glDeleteProgram(program);
}

void Shader::passUniform(const char* name, const vector<float> value)
{
	GLuint loc = glGetUniformLocation(program, name);
	switch (value.size())
	{
	case 0:
		return;
	case 1 :
		glUniform1f(loc, value[0]);
		break;
	case 2 :
		glUniform2f(loc, value[0], value[1]);
		break;
	case 3 :
		glUniform3f(loc, value[0], value[1], value[2]);
		break;
	case 4 :
		glUniform4f(loc, value[0], value[1], value[2], value[3]);
		break;
	}
}

void Shader::passUniform(const char* name, mat4x4 value)
{
	GLuint loc = glGetUniformLocation(program, name);
	glUniformMatrix4fv(loc, 1, GL_FALSE, &value[0][0]);
}

bool Shader::isCompiled(GLuint shader)
{
	bool result = true;
	int isValid = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &isValid);


	if (!isValid)
	{
		result = false;
		int logLength;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		char* log = new char[logLength > 0 ? logLength : 1]();
		glGetShaderInfoLog(shader, logLength, NULL, log);

		if (logStatus)
			cout << "(Shader " << shader << ") Shader compilation failed : \"" << log << '"' << endl;
		delete[] log;
	}
	else
		cout << "Shader " << shader << " compiled successfully." << endl;

	return result;
}

bool Shader::isReadyForLinking()
{
	if (logStatus)
		cout << "Checking shader for linking eligibility :" << endl;
	bool result = true;

	for (auto shader : { vert, frag })
	{
		cout << '\t' << "| ";
		result = result && isCompiled(shader);
	}

	return result;
}

bool Shader::isReadyForUse()
{
	int isValid = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &isValid);

	if (!isValid)
	{
		if (logStatus)
		{
			cout << "Shader program " << program << " is not ready for use. Make sure it compiled correctly." << endl;
			int logLength;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
			if (logLength > 0)
			{
				char* log = new char[logLength]();
				glGetProgramInfoLog(program, logLength, NULL, log);
				cout << '"' << log << '"' << endl;
				delete[] log;
			}
			
		}
	}
	//else if (logStatus)
	//		cout << "Shader program " << program << " is ready for use." << endl;

	return isValid;
}

void Shader::clearShaderSource()
{
	glDeleteShader(vert);
	glDeleteShader(frag);
}

string Shader::loadShaderSource(string file)
{
	string source = readContentFromFile(file);
	string folder = getFolderFromPath(file);

	string includeDirective = "#include";
	int includePos = source.find(includeDirective);
	while (includePos < source.size())
	{
		if (logStatus)
			cout << "Found an include directive while loading \"" << file << "\"." << endl;
		int start = source.find('"', includePos);
		int stop = source.find('"', start + 1);
		string path = source.substr(start + 1, stop - start - 1);
		string fullPath = folder + '/' + path;
		replaceAll(fullPath, "/", "\\");

		if (!filesystem::exists(fullPath))
		{
			if (logStatus)
				cout << "    Invalid path, moving on : " << fullPath << endl;
			includePos = source.find(includeDirective, includePos + 1);
			continue;
		}

		if (logStatus)
			cout << "Include path : " << fullPath << endl;
		string include = readContentFromFile(fullPath);
		if (logStatus)
			cout << "    Detected include content : " << endl << "--------------------------" << endl << include << endl << "--------------------------" << endl;
		source.replace(includePos, stop - includePos + 1, include);

		if (logStatus)
			cout << "    New source : " << endl << "--------------------------" << endl << source << endl << "--------------------------" << endl;

		includePos = source.find(includeDirective, includePos + 1);
	}

	return source;
}
