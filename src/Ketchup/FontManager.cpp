#include "FontManager.h"
#include "SpriteFont.h"
#include <unordered_map>

FontManager* FontManager::p_instance;

FontManager* FontManager::Instance()
{
	if (!p_instance) p_instance = new FontManager();
	return p_instance;
}

void FontManager::Load(MapKey k, std::string name)
{
	// check for duplicate keys
	assert(Instance()->m_fonts.find(k) == Instance()->m_fonts.end() && "Font name conflict");

	SpriteFont* fnt = new SpriteFont(name);
	Instance()->m_fonts.insert({ k, fnt });
}

SpriteFont* FontManager::Get(MapKey k)
{
	auto iter = Instance()->m_fonts.find(k);

	// check that key exists
	assert(iter != Instance()->m_fonts.end() && "Font does not exist");

	return iter->second;
}

void FontManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

FontManager::~FontManager()
{
	for each (std::pair<std::string, SpriteFont*> p in m_fonts)
	{
		delete p.second;
	}
}
