#ifndef CollisionTestSelfCommand_H
#define CollisionTestSelfCommand_H

#include "CollisionTestCommand.h"

class CollidableGroup;
class CollisionDispatcherBase;

class CollisionTestSelfCommand : public CollisionTestCommand 
{
public:

	CollisionTestSelfCommand() = delete;
	CollisionTestSelfCommand(CollidableGroup* pGroup, CollisionDispatcherBase* pDispatch);
	CollisionTestSelfCommand(const CollisionTestSelfCommand&) = delete;
	CollisionTestSelfCommand& operator = (const CollisionTestSelfCommand&) = delete;
	~CollisionTestSelfCommand();

	void Execute() override;

private:

	CollidableGroup* p_group;
	CollisionDispatcherBase* p_dispatch;

};

#endif
