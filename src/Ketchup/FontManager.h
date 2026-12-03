#ifndef FontManager_H
#define FontManager_H

#include <unordered_map>
#include <string>

#include "AzulCore.h"

class SpriteFont;

class FontManager
{
public:

	using MapKey = std::string;
	using StorageMap = std::unordered_map<MapKey, SpriteFont*>;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Loads a SpriteFont by its name and associates it with Key k. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">   	A MapKey (string) to associate the SpriteFont with. </param>
	/// <param name="name">	The name of the SpriteFont's .tga and .xml files without extensions. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Load(MapKey k, std::string name);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the SpriteFont associated with the given MapKey. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="k">	The MapKey (string). </param>
	///
	/// <returns>	A pointer to the SpriteFont. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static SpriteFont* Get(MapKey k);

private:
	static FontManager* Instance();

	FontManager() = default;
	FontManager(const FontManager&) = delete;
	FontManager& operator= (const FontManager&) = delete;
	~FontManager();

	static FontManager* p_instance;

	StorageMap m_fonts;

	// Attorney access
	friend class FontManagerAttorney;
	static void Free();
};

#endif