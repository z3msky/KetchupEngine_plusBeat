#ifndef CollisionManager_H
#define CollisionManager_H

#include <vector>
#include <list>

#include "CollisionDispatcher.h"
#include "CollisionDispatcherTerrain.h"
#include "CollisionTestPairCommand.h"
#include "CollisionTestSelfCommand.h"
#include "CollisionTestTerrainCommand.h"

class Collidable;
class CollidableGroup;

class CollisionManager
{
public:

	using CollidableGroupCollection = std::vector<CollidableGroup*>;
	using CollisionTestCommandList = std::list<CollisionTestCommand*>;

	using ColTypeID = int;
	static const ColTypeID CTID_UNDEFINED = -1;

	CollisionManager();
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator = (const CollisionManager&) = delete;
	~CollisionManager();

	void TestCollisions();

	void Register(Collidable* co);
	void Deregister(Collidable* co);

	template <typename C>
	ColTypeID GetTypeID()
	{
		static ColTypeID myTypeID = nextColTypeID++;

		SetGroupForTypeID(myTypeID);

		return myTypeID;
	}

	template<typename C1, typename C2>
	void SetCollisionPair()
	{
		//Trace::out("Set collision pair ID: %d, %d\n", GetTypeID<C1>(), GetTypeID<C2>());
		CollidableGroup* pG1 = GetColGroup(GetTypeID<C1>());
		CollidableGroup* pG2 = GetColGroup(GetTypeID<C2>());

		CollisionDispatcher<C1, C2>* pDispatch = new CollisionDispatcher<C1, C2>(); // deleted by CollisionTestPairCommand
		m_colTestCommands.push_back(new CollisionTestPairCommand(pG1, pG2, pDispatch));
	}

	template<typename C1>
	void SetCollisionSelf()
	{
		//Trace::out("Set collision pair ID: %d\n", GetTypeID<C1>());
		CollidableGroup* pG1 = GetColGroup(GetTypeID<C1>());

		CollisionDispatcher<C1, C1>* pDispatch = new CollisionDispatcher<C1, C1>(); // deleted by CollisionTestSelfCommand
		m_colTestCommands.push_back(new CollisionTestSelfCommand(pG1, pDispatch));
	}

	template<typename C1>
	void SetCollisionTerrain()
	{
		Trace::out("Set collision terrain ID: %d\n", GetTypeID<C1>());
		CollidableGroup* pG1 = GetColGroup(GetTypeID<C1>());

		CollisionDispatcherTerrain<C1>* pDispatch = new CollisionDispatcherTerrain<C1>(); // deleted by CollisionTerrainSelfCommand
		m_colTestCommands.push_back(new CollisionTestTerrainCommand(pG1, pDispatch));
	}

private:

	CollidableGroupCollection m_colGroups;
	CollisionTestCommandList m_colTestCommands;

	void SetGroupForTypeID(ColTypeID id);
	CollidableGroup* GetColGroup(ColTypeID id);

	static ColTypeID nextColTypeID;

};

#endif