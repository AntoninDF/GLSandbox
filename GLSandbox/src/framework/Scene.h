#pragma once
#include "../sceneObjects/SceneObject.h"
#include <vector>
#include <algorithm>
#include <stdio.h>

class Scene
{
public :
	Scene();
	Scene(SceneObject* obj[]);
	void update();
	bool addObject(SceneObject* obj);
	bool removeObject(SceneObject* obj);
	std::vector<SceneObject*>* getObjects();

private:
	std::vector<SceneObject*> objects = {};
};