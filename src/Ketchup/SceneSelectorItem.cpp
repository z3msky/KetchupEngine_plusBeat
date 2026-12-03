#include "SceneSelectorItem.h"

#include "MusicScene.h"
#include "SceneManager.h"

SceneSelectorItem::SceneSelectorItem(std::string text, Scene* scene)
	: SelectorListItem(text), p_scene(scene)
{
}

SceneSelectorItem::~SceneSelectorItem()
{
	if (p_scene) delete p_scene;
}

void SceneSelectorItem::Execute()
{
	SceneManager::SetNextScene(p_scene);
	p_scene = nullptr;
}