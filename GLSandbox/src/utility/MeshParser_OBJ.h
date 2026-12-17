#pragma once
#include "TextUtils.h"
#include "Shader.h"
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include "Mesh.h"

Mesh LoadMesh_OBJ(string path);

string getIdentifier(string line);

vector<float> getValues(string line);
vector<Vertex> getVertices(string line);
vector<Vertex> getVertices(string line, vector<vec3>& P, vector<vec3>& N, vector<vec4>& C, vector<vec2>& UV0);
