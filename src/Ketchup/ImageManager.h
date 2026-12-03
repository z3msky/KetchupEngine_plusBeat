#ifndef ImageManager_H
#define ImageManager_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"

class ImageManager
{
public:

	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, Image*>;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Creates an Image using the Texture and dimensions specified and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">  	A MapKey (string) to associate the Image with. </param>
	/// <param name="tex">	The Texture from which to create the Image </param>
	/// <param name="x">  	(Optional) The desired top-left x coordinate. Default to 0.</param>
	/// <param name="y">  	(Optional) The desired top-left y coordinate. Default to 0.</param>
	/// <param name="w">  	(Optional) The desired width in pixels. Defaults to the width of the Texture.</param>
	/// <param name="h">  	(Optional) The desired height in pixels. Defaults to the height of the Texture. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, Texture* tex, int x = 0, int y = 0, int w = 0, int h = 0);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the Image associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the Image. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////

	static Image* Get(MapKey k);

private:
	static ImageManager* Instance();

	ImageManager() = default;
	ImageManager(const ImageManager&) = delete;
	ImageManager& operator= (const ImageManager&) = delete;
	~ImageManager();

	static ImageManager* p_instance;

	StorageMap m_terrains;

	// Attorney access
	friend class ImageManagerAttorney;
	static void Free();
};

#endif