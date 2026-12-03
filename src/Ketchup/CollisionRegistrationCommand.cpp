#include "CollisionRegistrationCommand.h"
#include "CollidableAttorney.h"

CollisionRegistrationCommand::CollisionRegistrationCommand(Collidable* dr)
	: p_co(dr)
{
}

void CollisionRegistrationCommand::Execute()
{
	CollidableAttorney::Register::RegisterToScene(p_co);
}