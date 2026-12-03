#include "MetaDisplay.h"

#include <iostream>
#include <fstream>

#include "KSprite.h"
#include "SpriteString.h"
#include "SpriteDisplay.h"
#include "SongMetadata.h"

MetaDisplay::MetaDisplay()
{
	Init();
}

MetaDisplay::MetaDisplay(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void MetaDisplay::Init()
{
	p_frameDefault = new KSprite("framebg60");
	p_info = new SpriteString("Select Song...", "Myanmar30");

	p_cover = new SpriteDisplay(this);
	
}

MetaDisplay::~MetaDisplay()
{
	delete p_frameDefault;
	delete p_info;
	delete p_cover;
}

void MetaDisplay::SetSong(SongMetadata* meta)
{
	std::string infoStr = meta->GetTitle() + "\n";
	infoStr += "by " + meta->GetArtist() + "\n";
	infoStr += "Chart by " + meta->GetChartCreator();

	p_info->SetText(infoStr);

	p_cover->SetSprite(meta->GetCover());
	p_cover->SetRelX(0.05f);
	p_cover->SetRelY(0.67f);
	p_cover->SetRelW(0.4f);
	p_cover->SetRelH(0.3f);
}

void MetaDisplay::UpdatePosScale()
{
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(GetPixX(), GetPixY());
	p_frameDefault->SetPixWidth(GetPixW());
	p_frameDefault->SetPixHeight(GetPixH());

	p_info->SetPos(GetPixX() + (0.5f * GetPixW()), (GetPixH() * 0.75f) + GetPixY());

	SendPosToChildren();
}

void MetaDisplay::DrawUI()
{
	p_frameDefault->Render();
	p_info->Render();

	DrawChildren();
}