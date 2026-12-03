#ifndef KetchupAttorney_H
#define KetchupAttorney_H

#include "Ketchup.h"

class KetchupAttorney
{
public:

	class Settings
	{
		friend class EngineSettings;

		static void SetWindowName(Ketchup* k, const char* pWindowName) { k->SetWindowName(pWindowName); };
		static void SetWidthHeight(Ketchup* k, const int width, const int height) { k->SetWidthHeight(width, height); };
		static void SetVsync(Ketchup* k, bool enable) { k->SetVsync(enable); };


	};

	class Time
	{
		friend class FreezeTime;

		static float GetTimeInSeconds() { return Ketchup::GetTimeInSeconds(); }
	};
};

#endif