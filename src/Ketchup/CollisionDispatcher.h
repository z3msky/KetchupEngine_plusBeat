#ifndef CollisionDispatcher_H
#define CollisionDispatcher_H

#include "CollisionDispatcherBase.h"

template<typename C1, typename C2>
class CollisionDispatcher : public CollisionDispatcherBase
{
public:

	CollisionDispatcher() = default;
	CollisionDispatcher(const CollisionDispatcher&) = delete;
	CollisionDispatcher& operator = (const CollisionDispatcher&) = delete;
	~CollisionDispatcher() {};

	void TriggerCallbacks(Collidable* c1, Collidable* c2) override
	{
		C1* col1 = static_cast<C1*>(c1);
		C2* col2 = static_cast<C2*>(c2);

		col1->Collide(col2);
		col2->Collide(col1);
	}

};

#endif