#ifndef SHADERMANAGER_H
#define SHADERMANAGER_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"



class ShaderManager
{
public:
	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, ShaderObject*>;

	static const MapKey spriteKey;
	static const MapKey colorConstantKey;
	static const MapKey textureLightKey;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Loads a shader from path and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   	A MapKey (string) to associate the shader with. </param>
	/// <param name="path">	Pathname of the file. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, const char* path);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the ShaderObject associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the ShaderObject. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static ShaderObject* Get(MapKey k);

private:

	static ShaderManager* Instance();
	static ShaderManager* p_instance;

	ShaderManager();
	ShaderManager(const ShaderManager&) = delete;
	ShaderManager& operator= (const ShaderManager&) = delete;
	~ShaderManager();

	void privLoad(MapKey k, const char* path);

	StorageMap shaders;

	// Attorney Access
	friend class ShaderManagerAttorney;
	static void Free();

};

#endif