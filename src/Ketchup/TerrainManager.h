#ifndef TerrainManager_H
#define TerrainManager_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"

class Terrain;

class TerrainManager
{
public:

	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, Texture*>;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Builds a Terrain object . </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   	A MapKey (string) to associate the Terrain with. </param>
	/// <param name="hmPath">	Pathname of the heightmap file. </param>
	/// <param name="tex">	Pointer to the Texture for the Terrain </param>
	/// <param name="len">	Length of one side of the Terrain. </param>
	/// <param name="haxheight">	Maximum height of the Terrain. </param>
	/// <param name="ytrans">	Y offset of the Terrain. </param>
	/// <param name="RepeatU">	How many times the texture U should repeat on the Terrain. </param>
	/// <param name="RepeatV">	How many times the texture V should repeat on the Terrain. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, const char* hmPath, Texture* tex, float len, float maxheight, float ytrans, int RepeatU, int RepeatV);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the Terrain object associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 5/7/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the Terrain. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Terrain* Get(MapKey k);

private:

	static TerrainManager* Instance();
	static TerrainManager* p_instance;

	TerrainManager() = default;
	TerrainManager(const TerrainManager&) = delete;
	TerrainManager& operator= (const TerrainManager&) = delete;
	~TerrainManager();

	std::unordered_map<std::string, Terrain*> m_terrains;

	// Attorney Access
	friend class TerrainManagerAttorney;
	static void Free();

};

#endif