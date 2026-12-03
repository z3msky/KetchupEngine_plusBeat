#include "GoToSongSelect.h"

#include "TitleMenu.h"
#include "SongSelectScene.h"
#include "SceneManager.h"

GoToSongSelect::GoToSongSelect(TitleMenu* menu)
	: SelectorListItem("Song Select"), p_titleMenu(menu)
{
}

GoToSongSelect::~GoToSongSelect()
{
}

void GoToSongSelect::OnSelect()
{
	if (p_titleMenu) p_titleMenu->SetLogoBeat();
}

void GoToSongSelect::Execute()
{
	Scene* nextScene = new SongSelectScene();
	SceneManager::SetNextScene(nextScene);
}