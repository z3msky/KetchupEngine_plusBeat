#ifndef SoundManagerAttorney_H
#define SoundManagerAttorney_H

#include "SoundManager.h"

class SoundManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		
		static void Free() { SoundManager::Free(); };
	};

};

#endif
