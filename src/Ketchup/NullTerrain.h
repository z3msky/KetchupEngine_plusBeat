#ifndef _NullTerrain
#define _NullTerrain

#include <AzulCore.h>
#include "Terrain.h"

class Texture;

class NullTerrain : public Terrain
{

public:

	NullTerrain() = default;
	NullTerrain(const NullTerrain&) = delete;
	NullTerrain& operator = (const NullTerrain&) = delete;
	~NullTerrain() = default;

	void DrawTerrain() override {};

};



#endif _TerrainModel