#include "SwapSceneUpdate.h"
#include "SceneManagerAttorney.h"
#include "SceneAttorney.h"
#include "Scene.h"

void SwapSceneUpdate::UpdateCurrentScene()
{
	SceneManagerAttorney::Swap::SwapScene();

	Scene* scene = SceneManager::GetCurrentScene();
	SceneAttorney::UpdateDraw::Update(scene);
}