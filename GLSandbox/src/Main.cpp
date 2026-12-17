#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>

#include "rendering/Shader.h"
#include "sceneObjects/all.h"
#include "framework/Application.h"
#include "utility/MeshParser_OBJ.h"

using namespace std;

void render();

vector<GLfloat> verts =
{
	-0.5f, 0.5f, 0.5f,

	0.5f, 0.5f, 0.5f,

	0.5f, -0.5f, 0.5f,

	-0.5f, -0.5f, 0.5f,

	-0.5f, 0.5f, -0.5f,

	0.5f, 0.5f, -0.5f,

	0.5f, -0.5f, -0.5f,

	-0.5f, -0.5f, -0.5f
};
vector<GLuint> tris =
{
	0, 2, 1, // Front
	0, 3, 2,
	0, 7, 3, // Left
	0, 4, 7,
	1, 2, 6, // Right
	1, 6, 5,
	4, 5, 6, // Back
	4, 6, 7,
	0, 1, 5, // Top
	0, 5, 4,
	3, 6, 2, // Bottom
	3, 7, 6
};
void setProjectionMatrix(const float& angleOfView, const float& near, const float& far, mat4& M)
{
	// set the basic projection matrix
	float scale = 1 / tan(angleOfView * 0.5 * 3.141592 / 180);
	M[0][0] = scale;  // scale the x coordinates of the projected point 
	M[1][1] = scale;  // scale the y coordinates of the projected point 
	M[2][2] = -far / (far - near);  // used to remap z to [0,1] 
	M[3][2] = -far * near / (far - near);  // used to remap z [0,1] 
	M[2][3] = -1;  // set w = -z 
	M[3][3] = 0;
}
int main()
{
	Application app;

	Camera cam = Camera();
	
	Shader defaultShader("Resources/Shaders/default.vert", "Resources/Shaders/default.frag");
	Shader solidShader("Resources/Shaders/default.vert", "Resources/Shaders/solidColor.frag");

	// Load multiple meshes
	vector<Mesh> meshes;
	for (string path : {
		//"Resources/Meshes/SM_Cylinder.obj",
		//	"Resources/Meshes/SM_Torus.obj",
			"Resources/Meshes/SM_Teapot.obj",
			//"Resources/Meshes/SM_Sphere.obj",
			//"Resources/Meshes/SM_Cone.obj",
			//"Resources/Meshes/SM_Plane.obj",
			//"Resources/Meshes/SM_Cube.obj"
	})
		meshes.push_back(LoadMesh_OBJ(path));

	for (int i = 0; i < meshes.size(); i++)
	{
		Mesh &mesh = meshes[i];

		mesh.transform.setScale(vec3(0.01f));
		//mesh.transform.setRotation(vec3(app.getTime() * 0.56f, app.getTime() * 0.37f, app.getTime()));
		//mesh.transform.setPosition(vec3(0.1 * i, 0, 0));
	}


	auto render = [&]()
	{
		app.window.fill(0.07f, 0.13f, 0.17f, 0.5f);

		cam.update(*app.window);

		for (int i = 0; i < meshes.size(); i++)
		{
			Mesh mesh = meshes[i];
			
			mesh.shader = defaultShader;
			mesh.drawMode = RENDER_SOLID;
			cam.render(mesh);
			mesh.shader = solidShader;
			mesh.drawMode = RENDER_WIREFRAME;
			cam.render(mesh);

		}

		
	};
	app.setUpdateCallback(render);

	
	// Main loop
	while (app.running)
	{
		cout << "   " << cam.transform.position.x << " " << cam.transform.position.y << " " << cam.transform.position.z << endl;
		app.update();
	}
	for (int i = 0; i < meshes.size(); i++)
		meshes[i].clear();
	app.terminate();

	return 0;
}

