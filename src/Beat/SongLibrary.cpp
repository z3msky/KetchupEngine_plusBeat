#include "SongLibrary.h"

#include <iostream>
#include <fstream>

#include "KSprite.h"
#include "SelectorList.h"
#include "SongSelectorItem.h"
#include "MetaDisplay.h"
#include "InputDelayAlarm.h"

SongLibrary::SongLibrary()
{
	Init();
}

SongLibrary::SongLibrary(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void SongLibrary::Init()
{
	p_inputDelay = new InputDelayAlarm(this);
	p_frameDefault = new KSprite("framebg60");

	p_songList = new SelectorList(this);
	p_songList->SetRelX(0.025f);
	p_songList->SetRelY(0.05f);
	p_songList->SetRelW(0.4625f);
	p_songList->SetRelH(0.90f);

	p_songData = new MetaDisplay(this);
	p_songData->SetRelX(0.5125f);
	p_songData->SetRelY(0.05f);
	p_songData->SetRelW(0.4625f);
	p_songData->SetRelH(0.90f);

	ReadSongData();
}

SongLibrary::~SongLibrary()
{
	delete p_frameDefault;
	delete p_songList;
	delete p_songData;
	delete p_inputDelay;
}

void SongLibrary::ReadSongData()
{
	Trace::out("-----\nReading maplist...\n");

	std::fstream mapList;
	mapList.open("Maps/maplist.txt", std::ios::in);

	assert("Couldn't read maplist" && mapList.is_open());

	std::string currSong;
	while (std::getline(mapList, currSong, '\n')) {
		Trace::out(" - %s\n", currSong.c_str());
		p_songList->AddItem(new SongSelectorItem(p_songData, currSong));
	}

	mapList.close();

	Trace::out("Done reading maplist...\n-----\n");
}

void SongLibrary::EnterScene()
{
	Drawable::SubmitRegistration();
	p_inputDelay->SubmitRegistration(0.2f);
}

void SongLibrary::ExitScene()
{
	Drawable::SubmitDeregistration();
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);

	if (p_inputDelay->isRegisteredOrPending()) p_inputDelay->SubmitDeregistration();
}

void SongLibrary::SubmitForInput()
{
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_DOWN, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ARROW_UP, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(AZUL_KEY::KEY_ENTER, KeyEvent::KEY_PRESSED);
}

void SongLibrary::KeyPressed(AZUL_KEY k)
{
	switch (k)
	{
	case AZUL_KEY::KEY_ARROW_UP:
		p_songList->Prev();
		break;
	case AZUL_KEY::KEY_ARROW_DOWN:
		p_songList->Next();
		break;
	case AZUL_KEY::KEY_ENTER:
		p_songList->Choose();
		break;
	}
}

void SongLibrary::UpdatePosScale()
{
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(GetPixX(), GetPixY());
	p_frameDefault->SetPixWidth(GetPixW());
	p_frameDefault->SetPixHeight(GetPixH());

	SendPosToChildren();
}

void SongLibrary::Draw2D()
{
	DrawUI();
}

void SongLibrary::DrawUI()
{
	p_frameDefault->Render();

	DrawChildren();
}