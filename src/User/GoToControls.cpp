#include "GoToControls.h"

#include "ControlsScene.h"
#include "SongSelectScene.h"
#include "SceneManager.h"
#include "TitleMenu.h"

GoToControls::GoToControls(TitleMenu* menu)
	: SelectorListItem("Controls"), p_titleMenu(menu)
{
}

GoToControls::~GoToControls()
{
}

void GoToControls::OnSelect()
{
	p_titleMenu->SetLogoBeat();
}

void GoToControls::Execute()
{
	Scene* nextScene = new ControlsScene();
	SceneManager::SetNextScene(nextScene);
}