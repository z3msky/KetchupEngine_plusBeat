#ifndef CollisionDEREGISTRATIONCOMMAND_H
#define CollisionDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Collidable.h"

class CollisionDeregistrationCommand : public SceneRegistrationCommand
{
public:

	CollisionDeregistrationCommand() = delete;
	CollisionDeregistrationCommand(Collidable* co);
	CollisionDeregistrationCommand(const CollisionDeregistrationCommand&) = delete;
	CollisionDeregistrationCommand& operator = (const CollisionDeregistrationCommand&) = delete;
	~CollisionDeregistrationCommand() = default;

	void Execute() override;

private:

	Collidable* p_co;

};

#endif
