#ifndef FontManagerAttorney_H
#define FontManagerAttorney_H

#include "FontManager.h"

class FontManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { FontManager::Free(); };
	};

};

#endif
