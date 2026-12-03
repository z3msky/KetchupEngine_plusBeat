#ifndef TerrainManagerAttorney_H
#define TerrainManagerAttorney_H

#include "TerrainManager.h"

class TerrainManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { TerrainManager::Free(); };
	};

};

#endif
