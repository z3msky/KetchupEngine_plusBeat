#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"

class ModelManager
{
public:

	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, Model*>;

	static const MapKey spriteKey;
	static const MapKey unitBoxKey;
	static const MapKey unitSphereKey;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Loads a Model from path and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   	A MapKey (string) to associate the Model with. </param>
	/// <param name="path">	Pathname of the file. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, const char* path);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Creates the Premade Model specified by pm and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k"> 	A MapKey (string) to associate the Model with. </param>
	/// <param name="pm">	The Premade Model to generate. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, Model::PreMadeModels pm);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the Model associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the Model. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Model* Get(const MapKey k);

private:

	static ModelManager* Instance();
	static ModelManager* p_instance;

	ModelManager();
	ModelManager(const ModelManager&) = delete;
	ModelManager& operator= (const ModelManager&) = delete;
	~ModelManager();

	void privLoad(MapKey k, const char* path);
	void privLoad(MapKey k, Model::PreMadeModels pm);

	StorageMap models;

	// Attorney Access
	friend class ModelManagerAttorney;
	static void Free();

};

#endif