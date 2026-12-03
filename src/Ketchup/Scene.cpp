#include "Scene.h"
#include "CollisionManager.h"
#include "CollidableAttorney.h"
#include "VisualizerAttorney.h"
#include "ScreenLogAttorney.h"
#include "UICanvas.h"

Scene::Scene()
{
	p_canvas = new UICanvas();
	p_canvas->AdjustToWindowSize();
}

Scene::~Scene()
{
	delete p_canvas;
}

void Scene::Update()
{
	//p_canvas->AdjustToWindowSize();

	//Trace::out("NEW FRAME ----------------\n");

	//ScreenLogAttorney::GoBackSign::Clear();
	RegBroker.ExecuteCommands();

	TopOfFrame();
	AlarmMgr.Process();
	InputMgr.Process();
	UpdateMgr.Process();
	CollisionMgr.TestCollisions();

	//ScreenLogAttorney::GoBackSign::UpdateTextDisplay();
}

void Scene::Draw()
{
	TerrainMgr.DrawCurrentTerrain();
	DrawMgr.Process();
	VisualizerAttorney::Render::RenderAll();
}

Camera* Scene::GetMainCam()
{
	return CameraMgr.GetMainCam();
}

Camera* Scene::GetUICam()
{
	return CameraMgr.GetUICam();
}

void Scene::SetTerrain(std::string mapKey)
{
	TerrainMgr.SetTerrain(mapKey);
}

Terrain* Scene::GetTerrain()
{
	return TerrainMgr.GetCurrentTerrain();
}

UICanvas* Scene::GetCanvas()
{
	return p_canvas;
}

void Scene::SubmitCommand(SceneRegistrationCommand* c)
{
	RegBroker.SubmitCommand(c);
}

void Scene::Register(Updatable* up)
{
	UpdateMgr.Register(up);
}

void Scene::Deregister(Updatable* up)
{
	UpdateMgr.Deregister(up);
}

void Scene::Register(Drawable* dr)
{
	DrawMgr.Register(dr);
}

void Scene::Deregister(Drawable* dr)
{
	DrawMgr.Deregister(dr);
}

float Scene::Register(Alarm* al, float sec)
{
	return AlarmMgr.Register(al, sec);
}

void Scene::Deregister(Alarm* al)
{
	AlarmMgr.Deregister(al);
}

void Scene::Register(Inputable* in, InputKey k, KeyEvent ev)
{
	InputMgr.Register(in, k, ev);
}

void Scene::Deregister(Inputable* in, InputKey k, KeyEvent ev)
{
	InputMgr.Deregister(in, k, ev);
}

void Scene::Register(Collidable* co)
{
	CollisionMgr.Register(co);
}

void Scene::Deregister(Collidable* co)
{
	CollisionMgr.Deregister(co);
}