#include "TerrainManager.h"
#include "Terrain.h"

TerrainManager* TerrainManager::p_instance;

TerrainManager* TerrainManager::Instance()
{
	if (!p_instance) p_instance = new TerrainManager();
	return p_instance;
}

void TerrainManager::Load(MapKey k, const char* hmPath, Texture* tex, float len, float maxheight, float ytrans, int RepeatU, int RepeatV)
{
	// check for duplicate keys
	assert(Instance()->m_terrains.find(k) == Instance()->m_terrains.end() && "Texture name conflict");

	Terrain* t = new Terrain(hmPath, tex, len, maxheight, ytrans, RepeatU, RepeatV);
	Instance()->m_terrains.insert(std::pair<std::string, Terrain*>(k, t));
}

Terrain* TerrainManager::Get(MapKey k)
{
	auto iter = Instance()->m_terrains.find(k);

	// check that key exists
	assert(iter != Instance()->m_terrains.end() && "Terrain does not exist");

	return iter->second;
}

void TerrainManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

TerrainManager::~TerrainManager()
{
	for each (std::pair<std::string, Terrain*> p in m_terrains)
	{
		delete p.second;
	}
}
