#include "GoToTankGame.h"

#include "TitleMenu.h"
#include "StageScene.h"
#include "SceneManager.h"

GoToTankGame::GoToTankGame(TitleMenu* menu)
	: SelectorListItem("Ketchup Tank"), p_titleMenu(menu)
{
}

GoToTankGame::~GoToTankGame()
{

}

void GoToTankGame::OnSelect()
{
	p_titleMenu->SetLogoTank();
}

void GoToTankGame::Execute()
{
	Scene* nextScene = new StageScene();
	SceneManager::SetNextScene(nextScene);
}