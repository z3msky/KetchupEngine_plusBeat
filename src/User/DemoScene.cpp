#include "DemoScene.h"

#include "TextureManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "WorldPlane.h"
#include "Skybox.h"

DemoScene::DemoScene()
{
	p_wp = new WorldPlane();
	//p_sb = new Skybox(TextureManager::Get("skybox"), 500);
}


void DemoScene::Init()
{
	p_wp->SubmitSceneEntry();
	//p_sb->SubmitSceneEntry();

	// Set camera position with up, lookAt, and pos Vects
	SceneManager::GetCurrentScene()->GetMainCam()->setOrientAndPosition(Vect(0, 1, 0), Vect(), Vect(0, 100, 100));

}

void DemoScene::End()
{
	p_wp->SubmitSceneExit();
	//p_sb->SubmitSceneExit();
}

DemoScene::~DemoScene()
{
	delete p_wp;
	//delete p_sb;
}