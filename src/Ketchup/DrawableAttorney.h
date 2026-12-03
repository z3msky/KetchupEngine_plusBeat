#ifndef DRAWABLEAttorney_H
#define DRAWABLEAttorney_H

#include "Drawable.h"

class DrawableAttorney
{
public:

	class Register
	{
		friend class DrawRegistrationCommand;
		static void RegisterToScene(Drawable* dr) { dr->RegisterToScene(); };
	};

	class Deregister
	{
		friend class DrawDeregistrationCommand;
		static void DeregisterFromScene(Drawable* dr) { dr->DeregisterFromScene(); };
	};

	class DeregRef
	{
		friend class DrawableManager;
		static DrawableManager::StorageListRef GetDeregRef(Drawable* dr) { return dr->GetDeregRef(); };
		static void SetDeregRef(Drawable* dr, DrawableManager::StorageListRef ref) { dr->SetDeregRef(ref); };
	};
};

#endif
