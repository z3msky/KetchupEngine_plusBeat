#ifndef CollidableGroupAttorney_H
#define CollidableGroupAttorney_H

#include "CollidableGroup.h"

class AABB;

class CollidableGroupAttorney
{
public:

	class Access
	{
		friend class CollisionTestPairCommand;
		friend class CollisionTestSelfCommand;
		friend class CollisionTestTerrainCommand;

		static CollidableGroup::CollidableList& GetCollidableList(CollidableGroup* group) { return group->GetCollidableList(); };
		static const AABB& GetGroupAABB(CollidableGroup* group) { return group->GetGroupAABB(); };
	};
};

#endif
