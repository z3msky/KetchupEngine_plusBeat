#include "SceneManager.h"
#include "NullScene.h"
#include "SceneAttorney.h"
#include "SwapSceneUpdate.h"
#include "DefaultSceneUpdate.h"

SceneManager* SceneManager::p_instance;

SceneManager* SceneManager::Instance()
{
	if (!p_instance) p_instance = new SceneManager();
	return p_instance;
}

SceneManager::SceneManager()
	: p_currScene(new NullScene()), p_nextScene(nullptr), p_updateStrategy(nullptr),
	  p_defaultUpdate(new DefaultSceneUpdate()), p_swapUpdate(new SwapSceneUpdate())
{
	p_updateStrategy = p_defaultUpdate;
	SceneAttorney::InitEnd::Init(p_currScene);
}

void SceneManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void SceneManager::UpdateCurrentScene()
{
	Instance()->p_updateStrategy->UpdateCurrentScene();
}

void SceneManager::DrawCurrentScene()
{
	SceneAttorney::UpdateDraw::Draw(GetCurrentScene());
}

SceneManager::~SceneManager()
{
	if (p_currScene)
	{
		SceneAttorney::InitEnd::End(p_currScene);
		delete p_currScene;
	}

	if (p_nextScene) delete p_nextScene;
	
	delete p_defaultUpdate;
	delete p_swapUpdate;

}

void SceneManager::SetNextScene(Scene* scene)
{
	SceneManager* ins = Instance();

	SceneAttorney::InitEnd::End(ins->p_currScene);
	ins->p_nextScene = scene;
	ins->p_updateStrategy = ins->p_swapUpdate;
}

void SceneManager::SetStartScene(Scene* start)
{
	SetNextScene(start);
}

void SceneManager::SwapScene()
{
	Trace::out("Swapping scene\n");

	SceneManager* ins = Instance();
	assert(ins->p_nextScene && "No next scene set");
	
	SceneAttorney::InitEnd::End(ins->p_currScene);
	delete ins->p_currScene;

	ins->p_currScene = ins->p_nextScene;
	ins->p_nextScene = nullptr;
	SceneAttorney::InitEnd::Init(ins->p_currScene);

	ins->p_updateStrategy = ins->p_defaultUpdate;
}

Scene* SceneManager::GetCurrentScene()
{
	return Instance()->p_currScene;
}