#ifndef ScreenLogAttorney_H
#define ScreenLogAttorney_H

#include "ScreenLog.h"

class ScreenLogAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { ScreenLog::Free(); };
	};

	class TextDisplay
	{
		friend class Scene;
		static void UpdateTextDisplay() { ScreenLog::UpdateTextDisplay(); };
		static void Clear() { ScreenLog::Clear(); };
	};

};

#endif
