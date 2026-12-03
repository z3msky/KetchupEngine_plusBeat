#ifndef CollisionTestTerrainCommand_H
#define CollisionTestTerrainCommand_H

#include "CollisionTestCommand.h"

class CollidableGroup;
class CollisionDispatcherBase;

class CollisionTestTerrainCommand : public CollisionTestCommand 
{
public:

	CollisionTestTerrainCommand() = delete;
	CollisionTestTerrainCommand(CollidableGroup* pGroup, CollisionDispatcherBase* pDispatch);
	CollisionTestTerrainCommand(const CollisionTestTerrainCommand&) = delete;
	CollisionTestTerrainCommand& operator = (const CollisionTestTerrainCommand&) = delete;
	~CollisionTestTerrainCommand();

	void Execute() override;

private:

	CollidableGroup* p_group;
	CollisionDispatcherBase* p_dispatch;

};

#endif
