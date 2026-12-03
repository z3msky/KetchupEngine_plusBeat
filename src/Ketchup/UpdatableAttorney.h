#ifndef UPDATABLEAttorney_H
#define UPDATABLEAttorney_H

#include "Updatable.h"

class UpdatableAttorney
{
public:

	class Register
	{
		friend class UpdateRegistrationCommand;
		static void RegisterToScene(Updatable* up) { up->RegisterToScene(); };
	};

	class Deregister
	{
		friend class UpdateDeregistrationCommand;
		static void DeregisterFromScene(Updatable* up) { up->DeregisterFromScene(); };
	};

	class DeregRef
	{
		friend class UpdatableManager;
		static UpdatableManager::StorageListRef GetDeregRef(Updatable* dr) { return dr->GetDeregRef(); };
		static void SetDeregRef(Updatable* dr, UpdatableManager::StorageListRef ref) { dr->SetDeregRef(ref); };
	};
};

#endif
