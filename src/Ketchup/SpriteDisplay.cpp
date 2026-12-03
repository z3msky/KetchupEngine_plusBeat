#include "SpriteDisplay.h"

#include "KSprite.h"

SpriteDisplay::SpriteDisplay()
{
	Init();
}

SpriteDisplay::SpriteDisplay(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void SpriteDisplay::Init()
{
	p_placeholder = new KSprite("framebg60");
	p_sprite = p_placeholder;
}

SpriteDisplay::~SpriteDisplay()
{
	delete p_placeholder;
}

void SpriteDisplay::SetSprite(KSprite* sprite)
{
	if (sprite) p_sprite = sprite;
	UpdatePosScale();
}

void SpriteDisplay::RemoveSprite()
{
	p_sprite = p_placeholder;
}

void SpriteDisplay::UpdatePosScale()
{
	p_sprite->SetPivot(0, 0);
	p_sprite->SetPos(GetPixX(), GetPixY());
	p_sprite->SetPixWidth(GetPixW());
	p_sprite->SetPixHeight(GetPixH());

	SendPosToChildren();
}

void SpriteDisplay::DrawUI()
{
	p_sprite->Render();

	DrawChildren();
}
