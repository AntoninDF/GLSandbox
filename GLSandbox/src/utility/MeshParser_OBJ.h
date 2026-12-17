#pragma once
#include "TextUtils.h"
#include "../sceneObjects/Mesh.h"

#include <sstream>
#include <iostream>

int LoadMesh_OBJ(string path, Mesh* mesh);

string getIdentifier(string line);

vector<float> getValues(string line);
vector<Vertex> getVertices(string line);
vector<Vertex> getVertices(string line, vector<vec3>& P, vector<vec3>& N, vector<vec4>& C, vector<vec2>& UV0);
