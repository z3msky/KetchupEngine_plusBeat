#ifndef EngineSettingsAttorney_H
#define EngineSettingsAttorney_H

#include "EngineSettings.h"

class EngineSettingsAttorney
{
public:

	class AttachGame
	{
		friend class Ketchup;

		static void Attach(EngineSettings* s, Ketchup* k) { s->Attach(k); };
	};

	class LoadInitEnd
	{
		friend class Ketchup;

		static void LoadResources(EngineSettings* s) { s->LoadResources(); };
		static void InitGame(EngineSettings* s) { s->InitGame(); };
		static void EndGame(EngineSettings* s) { s->EndGame(); };
	};
};

#endif
