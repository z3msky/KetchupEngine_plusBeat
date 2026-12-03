#ifndef TextureManagerAttorney_H
#define TextureManagerAttorney_H

#include "TextureManager.h"

class TextureManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { TextureManager::Free(); };
	};

};

#endif
