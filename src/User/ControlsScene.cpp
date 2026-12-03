#include "ControlsScene.h"

#include "TextureManager.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "RotatingSkybox.h"
#include "TitleMenu.h"
#include "GoBackSign.h"

ControlsScene::ControlsScene()
{
	m_allowGoBack = false;

	p_sb = new RotatingSkybox(TextureManager::Get("skybox"), 5000, 0.05f);

	p_goBack = new GoBackSign("title\n\n\n\n--Controls--\n\nMenu:\n\n     Up, Down:    Navigate\n     Enter:       Confirm\n     Tilde (~):   Go back\n\nKetchup Beat : \n\n     A, S, D, F:  Lane keys\n\nKetchup Tank : \n\n     W, S:        Move\n     A, D:        Turn\n     Mouse & click to fire\n", "Myanmar30");
	p_goBack->SetRelX(0.025f);
	p_goBack->SetRelY(0.05f);
	p_goBack->SetRelH(0.1f);
	p_goBack->SetRelW(0.95f);

}

ControlsScene::~ControlsScene()
{
	delete p_sb;
	delete p_goBack;
}

void ControlsScene::Init()
{
	p_sb->SubmitSceneEntry();
	p_goBack->SubmitSceneEntry();
}

void ControlsScene::End()
{
	p_sb->SubmitSceneExit();
}

void ControlsScene::TopOfFrame()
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


/*
"title\n\n\n\n\n\n--Controls--\n\nMenu:\n     Up, Down:    Navigate\n     Enter:       Confirm\n     Backspace:   Return\n\nKetchup Beat : \n     A, S, D, F:  Lane keys\n     Tilde(~) : Pause\n\nKetchup Tank : \n     W, S:        Move\n     A, D:        Turn\n     Tilde(~) : Pause\n"


"title\n\n\n\n\n\n--Controls--\n\nMenu:\n     Up, Down:    Navigate\n     Enter:       Confirm\n     Tilde (~):   Go back\n     Backspace:   Return\n\nKetchup Beat : \n     A, S, D, F:  Lane keys\n\nKetchup Tank : \n     W, S:        Move\n     A, D:        Turn\n"
*/