#pragma once
#include <iostream>
#include <vector>

#include "framework/Application.h"
#include "rendering/Shader.h"
#include "sceneObjects/all.h"
#include "framework/Inputs.h"
#include "framework/Scene.h"
#include "sceneObjects/Controller.h"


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
	Inputs::win = app.window;
	Scene currentScene = Scene();
	app.currentScene = &currentScene;

	Controller cameraController = Controller();
	cameraController.transform.addPosition(vec3(0.0f, 0.0f, -2.0f));
	currentScene.addObject(&cameraController);

	Camera cam = Camera();
	cam.setProjectionMode(PERSPECTIVE_PROJECTION);
	cam.transform.parent = &cameraController.transform;
	currentScene.addObject(&cam);
	
	Shader* solidShader = new Shader("Resources/Shaders/default.vert", "Resources/Shaders/solidColor.frag");

	// Load multiple meshes
	vector<Mesh> meshes;
	meshes.reserve(64);
	for (string path : {
		"Resources/Meshes/SM_Cylinder.obj",
			"Resources/Meshes/SM_Torus.obj",
			"Resources/Meshes/SM_Teapot.obj",
			"Resources/Meshes/SM_Sphere.obj",
			"Resources/Meshes/SM_Cone.obj",
			"Resources/Meshes/SM_Plane.obj",
			"Resources/Meshes/SM_Cube.obj"
	})
	{
		meshes.push_back(Mesh(path));
		currentScene.addObject(&meshes.back());
	}

	for (int i = 0; i < meshes.size(); i++)
	{
		Mesh &mesh = meshes[i];

		mesh.transform.setScale(vec3(0.01f));
		//mesh.transform.setRotation(vec3(app.getTime() * 0.56f, app.getTime() * 0.37f, app.getTime()));
		mesh.transform.setPosition(vec3(1.f * i - (meshes.size() - 1) / 2.0f, 0, 0));
	}


	auto render = [&]()
	{
		app.window.fill(0.07f, 0.13f, 0.17f, 0.5f);

		for (int i = 0; i < meshes.size(); i++)
		{
			Mesh mesh = meshes[i];
			
			mesh.shader = Shader::getDefault();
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
		//cout << "   Cam pos : " << cam.transform.position.x << " " << cam.transform.position.y << " " << cam.transform.position.z << endl;
		//cout << "   Cam rot : " << cam.transform.getForwardVector().x << " " << cam.transform.getForwardVector().y << " " << cam.transform.getForwardVector().z << endl << endl;
		app.update();
		
	}
	for (int i = 0; i < meshes.size(); i++)
		meshes[i].clear();
	app.terminate();

	return 0;
}

