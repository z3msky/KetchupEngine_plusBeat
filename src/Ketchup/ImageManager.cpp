#include "ImageManager.h"
#include <unordered_map>

ImageManager* ImageManager::p_instance;

ImageManager* ImageManager::Instance()
{
	if (!p_instance) p_instance = new ImageManager();
	return p_instance;
}

void ImageManager::Load(MapKey k, Texture* tex, int x, int y, int w, int h)
{
	// check for duplicate keys
	assert(Instance()->m_terrains.find(k) == Instance()->m_terrains.end() && "Texture name conflict");

	int rWidth;
	int rHeight;

	if (w == 0) rWidth = tex->getWidth();
	else rWidth = w;
	
	if (w == 0) rHeight = tex->getHeight();
	else rHeight = h;

	Image* img = new Image(tex, new Rect((float)x, (float)y, (float)rWidth, (float)rHeight));
	Instance()->m_terrains.insert(std::pair<std::string, Image*>(k, img));
}

Image* ImageManager::Get(MapKey k)
{
	auto iter = Instance()->m_terrains.find(k);

	// check that key exists
	assert(iter != Instance()->m_terrains.end() && "Texture does not exist");

	return iter->second;
}

void ImageManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

ImageManager::~ImageManager()
{
	for each (std::pair<std::string, Image*> p in m_terrains)
	{
		delete p.second;
	}
}
