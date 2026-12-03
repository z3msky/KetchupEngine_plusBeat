#include "SpriteString.h"

#include "SpriteFont.h"
#include "KSprite.h"
#include "Ketchup.h"
#include "FontManager.h"


SpriteString::SpriteString(std::string text, SpriteFont* font)
	: m_newLineCount(0), m_len(0), m_glyphs(nullptr), p_font(font),
	m_x(0), m_y(0), m_relW(1) , m_relH(1)
{
	SetText(text);
}

SpriteString::SpriteString(std::string text, std::string fontKey)
	: m_newLineCount(0), m_len(0), m_glyphs(nullptr), p_font(FontManager::Get(fontKey)),
	m_x(0), m_y(0), m_relW(1), m_relH(1)
{
	SetText(text);
}

SpriteString::~SpriteString()
{
	if (m_glyphs) delete[] m_glyphs;
}

void SpriteString::SetText(std::string text)
{
	m_text = text;
	
	m_newLineCount = 0;
	for (int i = 0; i < (int)text.size(); i++)
	{
		if (text[i] == '\n') m_newLineCount++;
	}

	privRebuild();
}

void SpriteString::SetPos(float x, float y)
{
	m_x = x;
	m_y = y;
}

void SpriteString::SetRelScale(float w, float h)
{
	m_relW = w;
	m_relH = h;
}

void SpriteString::privRebuild()
{
	if (m_glyphs) delete[] m_glyphs;

	m_len = m_text.length();
	m_glyphs = new Glyph * [m_len];

	for (int i = 0; i < m_len; i++)
	{
		m_glyphs[i] = p_font->GetGlyph(m_text[i]);
	}
}

void SpriteString::Render()
{
	float lineSpace = 0;
	for (int i = 0; i < m_len; i++)
	{
		if (m_glyphs[i] != nullptr)
		{
			// first non-newline glyph
			// Get font height
			lineSpace = m_glyphs[i]->GetHeight();

			// No need to look anymore
			i = m_len;
		}
	}


	float x = m_x;
	float y = m_y + lineSpace * ((float) m_newLineCount - 1);

	for (int i = 0; i < m_len; i++)
	{
		if (m_glyphs[i] == nullptr)
		{
			// New line
			x = m_x;
			y -= lineSpace;
		}
		else
		{
			// Draw glyph
			m_glyphs[i]->SetRelScale(m_relW, m_relH);
			m_glyphs[i]->SetPos(x, y);
			m_glyphs[i]->Render();
			x += m_glyphs[i]->GetWidth();
		}
	}
}