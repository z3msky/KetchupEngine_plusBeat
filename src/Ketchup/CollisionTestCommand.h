#ifndef CollisionTestCommand_H
#define CollisionTestCommand_H

#include "Command.h"

class CollisionTestCommand : public Command
{
public:
	CollisionTestCommand() = default;
	CollisionTestCommand(const CollisionTestCommand&) = delete;
	CollisionTestCommand& operator = (const CollisionTestCommand&) = delete;
	virtual ~CollisionTestCommand() {};

};

#endif
