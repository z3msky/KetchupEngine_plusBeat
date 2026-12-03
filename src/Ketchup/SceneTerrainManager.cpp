#include"SceneTerrainManager.h"
#include"NullTerrain.h"
#include"Ketchup.h"

SceneTerrainManager::SceneTerrainManager()
	: p_nullTerrain(new NullTerrain())
{
	p_currTerrain = p_nullTerrain;
}

SceneTerrainManager::~SceneTerrainManager()
{
	delete p_nullTerrain;
}

void SceneTerrainManager::SetTerrain(TerrainManager::MapKey mapKey)
{
	p_currTerrain = TerrainManager::Get(mapKey);
}

void SceneTerrainManager::DrawCurrentTerrain()
{
	p_currTerrain->DrawTerrain();
}

Terrain* SceneTerrainManager::GetCurrentTerrain()
{
	return p_currTerrain;
}