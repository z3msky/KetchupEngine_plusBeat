#ifndef CollisionTestPairCommand_H
#define CollisionTestPairCommand_H

#include "CollisionTestCommand.h"

class CollidableGroup;
class CollisionDispatcherBase;

class CollisionTestPairCommand : public CollisionTestCommand 
{
public:

	CollisionTestPairCommand() = delete;
	CollisionTestPairCommand(CollidableGroup* pG1, CollidableGroup* pG2, CollisionDispatcherBase* pDispatch);
	CollisionTestPairCommand(const CollisionTestPairCommand&) = delete;
	CollisionTestPairCommand& operator = (const CollisionTestPairCommand&) = delete;
	~CollisionTestPairCommand();

	void Execute() override;

private:

	CollidableGroup* p_group1;
	CollidableGroup* p_group2;
	CollisionDispatcherBase* p_dispatch;

};

#endif
