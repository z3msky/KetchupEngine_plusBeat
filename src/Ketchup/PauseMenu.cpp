#include "PauseMenu.h"

#include <iostream>
#include <fstream>

#include "KSprite.h"
#include "SelectorList.h"
#include "SongSelectorItem.h"
#include "GoToSongSelect.h"
#include "MetaDisplay.h"
#include "InputDelayAlarm.h"
#include "PauseMode.h"
#include "Paused.h"
#include "Unpaused.h"
#include "SongPlayer.h"

PauseMenu::PauseMenu(SongPlayer* player, std::string songName)
	: p_player(player)
{
	Init(songName);
}

PauseMenu::PauseMenu(UIWidget* parent, SongPlayer* player, std::string songName)
	: UIWidget(parent), p_player(player)
{
	Init(songName);
}

void PauseMenu::Init(std::string songName)
{
	p_paused = new Paused(this);
	p_unpaused = new Unpaused(this);
	p_currMode = p_unpaused;

	p_frameDefault = new KSprite("framebg60");

	p_options = new SelectorList(this);
	p_options->SetRelX(0.025f);
	p_options->SetRelY(0.05f);
	p_options->SetRelH(0.775f);
	p_options->SetRelW(0.95f);

	p_options->AddItem(new SongSelectorItem(nullptr, songName));
	p_options->AddItem(new GoToSongSelect(nullptr));

}

PauseMenu::~PauseMenu()
{
	delete p_paused;
	delete p_unpaused;
	delete p_frameDefault;

	delete p_options;
}

void PauseMenu::EnterScene()
{
	Drawable::SubmitRegistration();
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_GRAVE_ACCENT, KeyEvent::KEY_PRESSED);
}

void PauseMenu::ExitScene()
{
	Drawable::SubmitDeregistration();
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_GRAVE_ACCENT, KeyEvent::KEY_PRESSED);
}

void PauseMenu::KeyPressed(AZUL_KEY k)
{
	p_currMode->ProcessInput(k);
}

void PauseMenu::Pause()
{
	p_currMode = p_paused;
	p_player->Pause();
}

void PauseMenu::Unpause()
{
	p_currMode = p_unpaused;
	p_player->Play();
}

void PauseMenu::Next()
{
	p_options->Next();
}

void PauseMenu::Prev()
{
	p_options->Prev();
}

void PauseMenu::Choose()
{
	p_options->Choose();
}


void PauseMenu::UpdatePosScale()
{
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(GetPixX(), GetPixY());
	p_frameDefault->SetPixWidth(GetPixW());
	p_frameDefault->SetPixHeight(GetPixH());

	SendPosToChildren();
}

void PauseMenu::Draw2D()
{
	p_currMode->DrawMenu();
}

void PauseMenu::DrawUI()
{
	p_frameDefault->Render();

	DrawChildren();
}