#ifndef ShaderManagerAttorney_H
#define ShaderManagerAttorney_H

#include "ShaderManager.h"

class ShaderManagerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { ShaderManager::Free(); };
	};

};

#endif
