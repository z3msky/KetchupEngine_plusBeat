#ifndef TIMEMANAGERAttorney_H
#define TIMEMANAGERAttorney_H

#include "TimeManager.h"

class TimeManagerAttorney
{
public:
	class Time
	{
		friend class Ketchup;
		static float UpdateTime() { return TimeManager::UpdateTime(); }
	};

	class Memory
	{
		friend class Ketchup;
		static void Free() { TimeManager::Free(); };
	};
};

#endif
