#ifndef CollisionDispatcherBase_H
#define CollisionDispatcherBase_H

class Collidable;

class CollisionDispatcherBase
{
public:

	CollisionDispatcherBase() = default;
	CollisionDispatcherBase(const CollisionDispatcherBase&) = delete;
	CollisionDispatcherBase& operator = (const CollisionDispatcherBase&) = delete;
	virtual ~CollisionDispatcherBase() {};

	virtual void TriggerCallbacks(Collidable* c1, Collidable* c2) { c1; c2; };
	virtual void TriggerCallbacks(Collidable* c1) { c1; };

};

#endif