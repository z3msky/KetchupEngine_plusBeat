#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"

class TextureManager
{
public:

	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, Texture*>;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Loads a Texture from path and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   	A MapKey (string) to associate the texture with. </param>
	/// <param name="path">	Pathname of the file. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, const char* path);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Creates a single-pixel texture of the color specified and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   		A MapKey (string) to associate the texture with. </param>
	/// <param name = "r">		Red component of the color.
	/// <param name = "g">		Green component of the color.
	/// <param name = "b">		Blue component of the color.
	/// <param name = "alpha">	Alpha component of the color.
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, unsigned char r, unsigned char g, unsigned char b, unsigned char alpha = 255);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the Texture associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the Texture. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Texture* Get(MapKey k);

private:

	static TextureManager* Instance();
	static TextureManager* p_instance;

	TextureManager() = default;
	TextureManager(const TextureManager&) = delete;
	TextureManager& operator= (const TextureManager&) = delete;
	~TextureManager();

	std::unordered_map<std::string, Texture*> m_terrains;

	// Attorney Access
	friend class TextureManagerAttorney;
	static void Free();

};

#endif