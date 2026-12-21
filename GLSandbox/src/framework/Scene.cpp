#include "Scene.h"

Scene::Scene() {}
Scene::Scene(SceneObject* obj[])
{
    for (int i = 0; i < sizeof(obj) / sizeof(obj[0]); i++)
    {
        addObject(obj[i]);
    }
}

void Scene::update()
{
    for (auto obj : objects)
    {
        obj->update();
    }
}

bool Scene::addObject(SceneObject* obj)
{
    if (std::find(objects.begin(), objects.end(), obj) == objects.end())
    {
        objects.push_back(obj);
        return true;
    }
    return false;
}

bool Scene::removeObject(SceneObject* obj)
{
    auto index = std::find(objects.begin(), objects.end(), obj);
    if (index == objects.end())
    {
        return false;
    }
    objects.erase(index);
    return true;
}
