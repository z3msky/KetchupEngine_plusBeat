#include "ScoreReport.h"

#include "SongSelectScene.h"
#include "KSprite.h"
#include "SpriteString.h"
#include "MetaDisplay.h"
#include "SceneManager.h"

ScoreReport::ScoreReport()
{
	Init();
}

ScoreReport::ScoreReport(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void ScoreReport::Init()
{
	p_frameDefault = new KSprite("framebg60");
	p_continueText = new SpriteString("Press enter to return to song select...", "Myanmar30");

	p_metaDisplay = new MetaDisplay(this);
	p_metaDisplay->SetRelX(0.025f);
	p_metaDisplay->SetRelY(0.05f);
	p_metaDisplay->SetRelH(0.9f);
	p_metaDisplay->SetRelW(0.4f);

	SetRelX(0.025f);
	SetRelY(0.05f);
	SetRelH(0.9f);
	SetRelW(0.95f);
}

ScoreReport::~ScoreReport()
{
	delete p_frameDefault;
	delete p_continueText;
	delete p_metaDisplay;
}

void ScoreReport::SetMetadata(SongMetadata* meta)
{
	p_meta = meta;
	p_metaDisplay->SetSong(p_meta);
}

void ScoreReport::EnterScene()
{
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
	Drawable::SubmitRegistration();
}

void ScoreReport::ExitScene()
{
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
	Drawable::SubmitDeregistration();
}

void ScoreReport::KeyPressed(AZUL_KEY k)
{
	switch (k)
	{
	case AZUL_KEY::KEY_ENTER:
		SceneManager::SetNextScene(new SongSelectScene());
		break;
	}
}

void ScoreReport::UpdatePosScale()
{
	float x = GetPixX();
	float y = GetPixY();
	float w = GetPixW();
	float h = GetPixH();

	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(x, y);
	p_frameDefault->SetPixWidth(w);
	p_frameDefault->SetPixHeight(h);

	p_continueText->SetPos(x, y);

	SendPosToChildren();
}

void ScoreReport::Draw2D()
{
	DrawUI();
}

void ScoreReport::DrawUI()
{
	p_frameDefault->Render();
	p_continueText->Render();

	DrawChildren();
}