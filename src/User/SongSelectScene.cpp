#include "SongSelectScene.h"

#include "TitleScene.h"
#include "SceneManager.h"
#include "TextureManager.h"
#include "RotatingSkybox.h"
#include "SongLibrary.h"
#include "GoBackSign.h"


SongSelectScene::SongSelectScene()
{
	p_sb = new RotatingSkybox(TextureManager::Get("skybox"), 5000, 0.05f);

	p_songLib = new SongLibrary();
	p_songLib->SetRelX(0.025f);
	p_songLib->SetRelY(0.05f);
	p_songLib->SetRelH(0.855f);
	p_songLib->SetRelW(0.95f);

	p_goBack = new GoBackSign("title", "Myanmar30");
	p_goBack->SetRelX(0.025f);
	p_goBack->SetRelY(0.95f);
	p_goBack->SetRelH(0.1f);
	p_goBack->SetRelW(0.95f);
}

SongSelectScene::~SongSelectScene()
{
	delete p_sb;
	delete p_songLib;
	delete p_goBack;
}

void SongSelectScene::Init()
{
	m_allowGoBack = false;

	p_sb->SubmitSceneEntry();
	p_songLib->SubmitSceneEntry();
	p_goBack->SubmitSceneEntry();
}

void SongSelectScene::End()
{
	p_sb->SubmitSceneExit();
	p_songLib->SubmitSceneExit();
	p_goBack->SubmitSceneExit();
}

void SongSelectScene::TopOfFrame()
{
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_GRAVE_ACCENT))
	{
		if (m_allowGoBack)
		{
			Scene* title = new TitleScene();
			SceneManager::SetNextScene(title);
		}
	}
	else
	{
		m_allowGoBack = true;
	}
}