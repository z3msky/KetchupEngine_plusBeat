#include "SelectorListItem.h"

#include "KSprite.h"
#include "SpriteString.h"
#include "FontManager.h"

SelectorListItem::SelectorListItem()
{
	Init();
}

SelectorListItem::SelectorListItem(std::string text)
{
	Init();
	SetText(text);
}

void SelectorListItem::Init()
{
	p_frameDefault = new KSprite("framebg40");
	p_frameSelected = new KSprite("framebg");
	p_frameCurrent = p_frameDefault;

	m_text = "placeholder";
	p_textDisplay = new SpriteString(m_text, "Myanmar30");

	SetRelW(0.8f);
}

SelectorListItem::~SelectorListItem()
{
	delete p_frameDefault;
	delete p_frameSelected;
	delete p_textDisplay;
}

void SelectorListItem::SetText(std::string text)
{
	m_text = text;
	p_textDisplay->SetText(m_text);
}
void SelectorListItem::SetSelected(bool sel)
{
	if (sel != m_selected)
	{
		m_selected = sel;

		if (m_selected)
		{
			p_frameCurrent = p_frameSelected;
			OnSelect();
		}
		else
		{
			p_frameCurrent = p_frameDefault;
			OnDeselect();
		}
	}
}

void SelectorListItem::Execute()
{
	Trace::out("%s Executed\n", m_text.c_str());
}

void SelectorListItem::UpdatePosScale()
{
	float x = GetPixX();
	float y = GetPixY();
	float w = GetPixW();
	float h = GetPixH();

	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(x, y);
	p_frameDefault->SetPixWidth(w);
	p_frameDefault->SetPixHeight(h);

	p_frameSelected->SetPivot(0, 0);
	p_frameSelected->SetPos(x, y);
	p_frameSelected->SetPixWidth(w);
	p_frameSelected->SetPixHeight(h);

	p_textDisplay->SetPos(x, y + h);

	SendPosToChildren();
}

void SelectorListItem::DrawUI()
{
	p_frameCurrent->Render();
	p_textDisplay->Render();

	DrawChildren();
}
