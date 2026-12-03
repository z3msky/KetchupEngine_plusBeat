#ifndef SpriteString_H
#define SpriteString_H

#include <string>

class KSprite;
class SpriteFont;

class SpriteString
{
public:

	using Glyph = KSprite;

	SpriteString() = delete;
	SpriteString(std::string text, SpriteFont* font);
	SpriteString(std::string text, std::string fontKey);
	SpriteString(const SpriteString&) = delete;
	SpriteString& operator= (const SpriteString&) = delete;
	~SpriteString();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the position of the SpriteString. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="x">	The x coordinate. </param>
	/// <param name="y">	The y coordinate. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SetPos(float x, float y);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the relative scale of the SpriteString. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="w">	The width. </param>
	/// <param name="h">	The height. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SetRelScale(float w, float h);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the string to be displayed. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="text">	The text string. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SetText(std::string text);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Renders this SpriteString to the default UI camera. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void Render();

private:

	std::string m_text;
	int m_newLineCount;
	int m_len;
	Glyph** m_glyphs;
	SpriteFont* p_font;

	float m_origScrW;
	float m_origScrH;

	float m_x;
	float m_y;
	float m_scrFixedX;
	float m_scrFixedY;

	float m_relW;
	float m_relH;
	
	void privRebuild();

};

#endif