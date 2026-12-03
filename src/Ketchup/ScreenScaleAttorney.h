#ifndef ScreenScaleAttorney_H
#define ScreenScaleAttorney_H

#include "ScreenScale.h"

class ScreenScaleAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { ScreenScale::Free(); };
		static void Init() { ScreenScale::Init(); };
	};

};

#endif
