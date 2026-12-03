#include "TitleMenu.h"

#include <iostream>
#include <fstream>

#include "KSprite.h"
#include "SelectorList.h"
#include "SpriteDisplay.h"
#include "GoToSongSelect.h"
#include "GoToTankGame.h"
#include "GoToControls.h"

TitleMenu::TitleMenu()
{
	Init();
}

TitleMenu::TitleMenu(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void TitleMenu::Init()
{
	p_frameDefault = new KSprite("framebg60");

	p_beatLogo = new KSprite("beatlogo");
	p_tankLogo = new KSprite("tanklogo");

	p_logo = new SpriteDisplay(this);
	p_logo->SetSprite(p_beatLogo);
	p_logo->SetRelX(0.3f);
	p_logo->SetRelY(0.825f);
	p_logo->SetRelH(0.15f);
	p_logo->SetRelW(0.4f);

	p_menuList = new SelectorList(this);
	p_menuList->SetRelX(0.025f);
	p_menuList->SetRelY(0.05f);
	p_menuList->SetRelH(0.775f);
	p_menuList->SetRelW(0.95f);

	p_toSongs = new GoToSongSelect(this);
	p_menuList->AddItem(p_toSongs);

	p_toControls = new GoToControls(this);
	p_menuList->AddItem(p_toControls);

	p_toTank = new GoToTankGame(this);
	p_menuList->AddItem(p_toTank);

	SetRelX(0.025f);
	SetRelY(0.05f);
	SetRelH(0.9f);
	SetRelW(0.95f);
}

TitleMenu::~TitleMenu()
{
	delete p_frameDefault;
	delete p_logo;
	delete p_beatLogo;
	delete p_tankLogo;
	delete p_menuList;
}

void TitleMenu::EnterScene()
{
	Drawable::SubmitRegistration();
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
}

void TitleMenu::ExitScene()
{
	Drawable::SubmitDeregistration();
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
}

void TitleMenu::KeyPressed(AZUL_KEY k)
{
	switch (k)
	{
	case AZUL_KEY::KEY_ARROW_UP:
		p_menuList->Prev();
		break;
	case AZUL_KEY::KEY_ARROW_DOWN:
		p_menuList->Next();
		break;
	case AZUL_KEY::KEY_ENTER:
		p_menuList->Choose();
		break;
	}
}

void TitleMenu::SetLogoBeat()
{
	p_logo->SetSprite(p_beatLogo);
}

void TitleMenu::SetLogoTank()
{
	p_logo->SetSprite(p_tankLogo);
}

void TitleMenu::UpdatePosScale()
{
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(GetPixX(), GetPixY());
	p_frameDefault->SetPixWidth(GetPixW());
	p_frameDefault->SetPixHeight(GetPixH());

	SendPosToChildren();
}

void TitleMenu::Draw2D()
{
	DrawUI();
}

void TitleMenu::DrawUI()
{
	p_frameDefault->Render();

	DrawChildren();
}