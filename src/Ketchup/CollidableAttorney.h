#ifndef CollidableAttorney_H
#define CollidableAttorney_H

#include "Collidable.h"
#include "CollidableGroup.h"

class CollidableAttorney
{
public:

	class Register
	{
		friend class CollisionRegistrationCommand;
		static void RegisterToScene(Collidable* dr) { dr->RegisterToScene(); };
	};

	class Deregister
	{
		friend class CollisionDeregistrationCommand;
		static void DeregisterFromScene(Collidable* dr) { dr->DeregisterFromScene(); };
	};

	class DeregRef
	{
		friend class CollidableGroup;
		static CollidableGroup::CollidableListRef GetDeregRef(Collidable* co) { return co->GetDeregRef(); };
		static void SetDeregRef(Collidable* co, CollidableGroup::CollidableListRef ref) { co->SetDeregRef(ref); };
	};

	class TypeID
	{
		friend class CollisionManager;
		static CollisionManager::ColTypeID GetTypeID(Collidable* co) { return co->GetTypeID(); };
	};

	class Colliders
	{
		friend class CollisionTestSelfCommand;
		friend class CollisionTestPairCommand;

		static const CollisionVolume& GetCollisionVolume(Collidable* c) { return c->GetCollisionVolume(); };
		static const BSphere& GetBSphere(Collidable* c) { return c->GetBSphere(); };
	};
};

#endif
