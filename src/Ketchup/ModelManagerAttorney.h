#ifndef ModelManagerAttorney_H
#define ModelManagerAttorney_H

#include "ModelManager.h"

class ModelManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { ModelManager::Free(); };
	};

};

#endif
