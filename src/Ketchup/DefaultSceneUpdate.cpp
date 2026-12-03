#include "DefaultSceneUpdate.h"
#include "SceneManagerAttorney.h"
#include "SceneAttorney.h"
#include "Scene.h"

void DefaultSceneUpdate::UpdateCurrentScene()
{
	Scene* scene = SceneManager::GetCurrentScene();
	SceneAttorney::UpdateDraw::Update(scene);
}