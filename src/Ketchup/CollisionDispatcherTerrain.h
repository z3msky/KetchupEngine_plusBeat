#ifndef CollisionDispatcherTerrain_H
#define CollisionDispatcherTerrain_H

#include "CollisionDispatcherBase.h"

template<typename C1>
class CollisionDispatcherTerrain : public CollisionDispatcherBase
{
public:

	CollisionDispatcherTerrain() = default;
	CollisionDispatcherTerrain(const CollisionDispatcherTerrain&) = delete;
	CollisionDispatcherTerrain& operator = (const CollisionDispatcherTerrain&) = delete;
	~CollisionDispatcherTerrain() {};

	void TriggerCallbacks(Collidable* c1) override
	{
		C1* col1 = static_cast<C1*>(c1);

		col1->CollideTerrain();
	}

};

#endif