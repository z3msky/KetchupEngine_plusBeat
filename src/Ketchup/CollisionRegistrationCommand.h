#ifndef CollisionRegistrationCommand_H
#define CollisionRegistrationCommand_H

#include "SceneRegistrationCommand.h"
#include "Collidable.h"

class CollisionRegistrationCommand : public SceneRegistrationCommand
{
public:

	CollisionRegistrationCommand() = delete;
	CollisionRegistrationCommand(Collidable* dr);
	CollisionRegistrationCommand(const CollisionRegistrationCommand&) = delete;
	CollisionRegistrationCommand& operator = (const CollisionRegistrationCommand&) = delete;
	~CollisionRegistrationCommand() = default;

	void Execute() override;

private:

	Collidable* p_co;

};

#endif
