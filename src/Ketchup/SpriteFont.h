// SpriteFont

#ifndef _SpriteFont
#define _SpriteFont

#include <string>
#include <map>
#include <xmllite.h>

class KSprite;
class Texture;

class SpriteFont
{
public:

	using Key = int;
	using Glyph = KSprite;
	using FontMap = std::map<Key, Glyph*>;

	SpriteFont() = delete;
	SpriteFont(std::string name);
	~SpriteFont();
	SpriteFont(const SpriteFont&) = delete;
	SpriteFont& operator=(const SpriteFont&) = delete;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the Glyph for a given character in the font. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="c">	The character. </param>
	///
	/// <returns>	A pointer to a KSprite Glyph for the character, nullptr for newlines, or a '@' Glyph if no corresponding Glyph exists. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Glyph* GetGlyph(char c);

private:

	std::string m_name;
	Texture* p_tex;
	FontMap m_fontmap;

	void XMLtoCollection(std::string filename);
	void ElementTextToInt(IXmlReader* pReader, int& out);

};

#endif _SpriteFont