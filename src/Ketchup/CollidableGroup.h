#ifndef CollidableGroup_H
#define CollidableGroup_H

#include <list>
#include "CollisionManager.h"
#include "AABB.h"

class Collidable;

class CollidableGroup
{
public:

	using CollidableList = std::list<Collidable*>;
	using CollidableListRef = CollidableList::iterator;

	CollidableGroup() = delete;
	CollidableGroup(CollisionManager::ColTypeID id);
	CollidableGroup(const CollidableGroup&) = delete;
	CollidableGroup& operator = (const CollidableGroup&) = delete;
	~CollidableGroup() {};

	void Register(Collidable* co);
	void Deregister(Collidable* co);

	CollisionManager::ColTypeID GetTypeID();

private:

	CollisionManager::ColTypeID m_id;
	CollidableList m_collidables;
	AABB m_groupAABB;

	// Attorney Access
	friend class CollidableGroupAttorney;

	CollidableList& GetCollidableList();
	const AABB& GetGroupAABB();

};

#endif