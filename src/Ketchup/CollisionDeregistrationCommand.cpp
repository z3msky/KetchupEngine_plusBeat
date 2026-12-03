#include "CollisionDeregistrationCommand.h"
#include "CollidableAttorney.h"

CollisionDeregistrationCommand::CollisionDeregistrationCommand(Collidable* co)
	: p_co(co)
{
}

void CollisionDeregistrationCommand::Execute()
{
	CollidableAttorney::Deregister::DeregisterFromScene(p_co);
}