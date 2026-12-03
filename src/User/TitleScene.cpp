#include "TitleScene.h"

#include "TextureManager.h"

#include "RotatingSkybox.h"
#include "TitleMenu.h"

TitleScene::TitleScene()
{
	p_sb = new RotatingSkybox(TextureManager::Get("skybox"), 5000, -0.05f);
	p_menu = new TitleMenu();
}

TitleScene::~TitleScene()
{
	delete p_sb;
	delete p_menu;
}

void TitleScene::Init()
{
	p_sb->SubmitSceneEntry();
	p_menu->SubmitSceneEntry();
}

void TitleScene::End()
{
	p_sb->SubmitSceneExit();
	p_menu->SubmitSceneExit();
}

void TitleScene::TopOfFrame()
{
}