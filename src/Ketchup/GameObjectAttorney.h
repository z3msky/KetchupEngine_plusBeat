#ifndef GameObjectAttorney_H
#define GameObjectAttorney_H

#include "GameObject.h"

class GameObjectAttorney
{
public:

	class Registration
	{
		friend class GameObjectRegistrationCommand;
		friend class GameObjectDeregistrationCommand;

		static void TriggerSceneEntry(GameObject* go) { go->privEnterScene(); };
		static void TriggerSceneExit(GameObject* go) { go->privExitScene(); };
	};
};

#endif
