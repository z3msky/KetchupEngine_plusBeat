#ifndef ImageManagerAttorney_H
#define ImageManagerAttorney_H

#include "ImageManager.h"

class ImageManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { ImageManager::Free(); };
	};

};

#endif
