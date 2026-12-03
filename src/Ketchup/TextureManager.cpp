#include "TextureManager.h"
#include <unordered_map>

TextureManager* TextureManager::p_instance;

TextureManager* TextureManager::Instance()
{
	if (!p_instance) p_instance = new TextureManager();
	return p_instance;
}

void TextureManager::Load(MapKey k, const char* const path)
{
	// check for duplicate keys
	assert(Instance()->m_terrains.find(k) == Instance()->m_terrains.end() && "Texture name conflict");

	Texture* t = new Texture(path);
	Instance()->m_terrains.insert(std::pair<std::string, Texture*>(k, t));
}

void TextureManager::Load(MapKey k, unsigned char r, unsigned char g, unsigned char b, unsigned char alpha)
{
	// check for duplicate keys
	assert(Instance()->m_terrains.find(k) == Instance()->m_terrains.end() && "Texture name conflict");

	Texture* t = new Texture(r, g, b, alpha);
	Instance()->m_terrains.insert(std::pair<std::string, Texture*>(k, t));
}

Texture* TextureManager::Get(MapKey k)
{
	auto iter = Instance()->m_terrains.find(k);

	// check that key exists
	assert(iter != Instance()->m_terrains.end() && "Texture does not exist");

	return iter->second;
}

void TextureManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

TextureManager::~TextureManager()
{
	for each (std::pair<std::string, Texture*> p in m_terrains)
	{
		delete p.second;
	}
}
