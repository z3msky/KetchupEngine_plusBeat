#ifndef SceneTerrainManager_H
#define SceneTerrainManager_H

#include <string>
#include "TerrainManager.h"

class SceneTerrainManager
{
public:

	SceneTerrainManager();
	SceneTerrainManager(const SceneTerrainManager&) = delete;
	SceneTerrainManager& operator = (const SceneTerrainManager&) = delete;
	~SceneTerrainManager();

	void SetTerrain(TerrainManager::MapKey mapKey);
	Terrain* GetCurrentTerrain();
	void DrawCurrentTerrain();

private:

	Terrain* p_currTerrain;
	Terrain* p_nullTerrain;

};

#endif