#include "MeshParser_OBJ.h"

int LoadMesh_OBJ(string path, Mesh* mesh)
{
	int extLoc = path.find_last_of('.', path.size());
	int extLen = path.size() - extLoc;
	if (extLen <= 0)
	{
		cout << "Couldn't load mesh at path : " << path << "\" because it has no extension. It was replaced by a single primitive to avoid render crashes." << endl;
		return -1;
	}
	string ext = path.substr(extLoc + 1, extLen);
	cout << "Extension for path '" << path << "' is " << ext << endl;
	if (!ext._Equal("obj"))
	{
		cout << "Couldn't load mesh at path : " << path << "\" because it is not an obj file. It was replaced by a single primitive to avoid render crashes." << endl;
		return -1;
	}


	bool log = false;
	vector<vec3> P;
	vector<vec3> N;
	vector<vec4> C;
	vector<vec2> UV0;
	vector<Vertex> verts;
	vector<uint> triangles;

	string line;
	ifstream file(path);

	vec3 min, max;

	while (getline(file, line))
	{
		auto id = getIdentifier(line);
		if (log)
			cout << id << endl;

		vector<float> values;
		if (id == "v" || id == "vn" || id == "vt")
		{
			values = getValues(line);
			if (log)
				cout << "Values read for attribute : " << id << " | " << values.size() << endl;

			// Positions
			if (id == "v" && values.size() >= 3)
				P.push_back(vec3(values[0], values[1], values[2]));

			// Normals
			if (id == "vn" && values.size() >= 3)
				N.push_back(vec3(values[0], values[1], values[2]));

			// Colors
			if (id == "v" && values.size() >= 6)
				C.push_back(vec4(values[3], values[4], values[5], 1.0f)); // No support for alpha import

			// UV0
			if (id == "vt" && values.size() >= 2)
				UV0.push_back(vec2(values[0], values[1]));
		}

		// Vertex layout
		if (id == "f")
		{
			int vertCount = verts.size();
			auto newVerts = getVertices(line, P, N, C, UV0);
			for (auto& vert : newVerts)
			{
				verts.push_back(vert);
				max.x = std::max(max.x, vert.position.x);
				max.y = std::max(max.y, vert.position.y);
				max.z = std::max(max.z, vert.position.z);
				min.x = std::min(min.x, vert.position.x);
				min.y = std::min(min.y, vert.position.y);
				min.z = std::min(min.z, vert.position.z);
			}
			int triCount = newVerts.size() - 2;
			for (int i = 1; i < triCount + 1; i++)
			{
				triangles.push_back(vertCount);
				triangles.push_back(vertCount + i);
				triangles.push_back(vertCount + i + 1);
			}
		}


	}
	
	if (log)
	{
		for (int i = 0; i < verts.size(); i++)
		{
			cout << i << " Vertex : \n" <<
				"    " << verts[i].position.x << '\n' <<
				"    " << verts[i].position.y << '\n' <<
				"    " << verts[i].position.z << '\n';
		}
	}

	for (int i = 0 ; i < triangles.size() ; i += 3)
	{
		auto vert0 = verts[triangles[i]];
		auto vert1 = verts[triangles[i + 1]];
		auto vert2 = verts[triangles[i + 2]];
		if (log)
		{
			cout << "Triangle : \n" <<
				"    " << i << " (" << triangles[i + 0] << ") : " << vert0.position.x << " " << vert0.position.y << " " << vert0.position.z << endl <<
				"    " << i + 1 << " (" << triangles[i + 1] << ") : " << vert1.position.x << " " << vert1.position.y << " " << vert1.position.z << endl <<
				"    " << i + 2 << " (" << triangles[i + 2] << ") : " << vert2.position.x << " " << vert2.position.y << " " << vert2.position.z << endl;
		}
	}

	*mesh = Mesh(verts, triangles, Shader::getDefault());
	return 0;
}

string getIdentifier(string line)
{
	int splitter = line.find(' ');
	string id = line.substr(0, splitter);
	return id;
}

vector<float> getValues(string line)
{
	vector<string> substrings;
	string current = "";
	for (int i = 0; i < line.size(); i++)
	{
		bool isNumericChar = string("0123456789.-").find(line[i]) < 12;
		if (current == "" && !isNumericChar)
			continue;

		if (isNumericChar)
			current += line[i];

		if (line[i] == ' ')
		{
			substrings.push_back(current);
			current = "";
		}
	}
	if (current != "")
		substrings.push_back(current);

	vector<float> out;
	for (auto substring : substrings)
		out.push_back(stof(substring));
	return out;
}

// Claude.ai
static size_t resolve(const string& s, size_t count)
{
	int i = std::stoi(s);
	return i > 0 ? i - 1 : count + i;
}

// Claude.ai
vector<Vertex> getVertices(string line, vector<vec3> &P, vector<vec3> &N, vector<vec4> &C, vector<vec2> &UV0)
{
	vector<Vertex> out;
	std::istringstream stream(line);
	string token;
	stream >> token; // skip "f"

	while (stream >> token) // one corner: v, v/vt, v//vn or v/vt/vn
	{
		std::istringstream corner(token);
		string v, vt, vn;
		std::getline(corner, v, '/');
		std::getline(corner, vt, '/');
		std::getline(corner, vn, '/');

		Vertex vertex{ vec3(0.f), vec3(0.f), vec4(1.f), vec2(0.f) }; // defaults

		size_t p = resolve(v, P.size());
		vertex.position = P.at(p);
		if (p < C.size()) vertex.color = C[p];
		if (!vt.empty()) vertex.UV0 = UV0.at(resolve(vt, UV0.size()));
		if (!vn.empty()) vertex.normal = N.at(resolve(vn, N.size()));

		out.push_back(vertex);
	}
	return out;
}