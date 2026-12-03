#include "CollisionManager.h"
#include "CollidableGroup.h"
#include "CollidableAttorney.h"

CollisionManager::ColTypeID CollisionManager::nextColTypeID = 0;

CollisionManager::CollisionManager()
	: m_colGroups(1, nullptr)
{

}

CollisionManager::~CollisionManager()
{
	for each (CollidableGroup * cg in m_colGroups) delete cg;
	for each (CollisionTestCommand * c in m_colTestCommands) delete c;
}

void CollisionManager::TestCollisions()
{
	for each (CollisionTestCommand* c in m_colTestCommands)
	{
		c->Execute();
	}
}

void CollisionManager::SetGroupForTypeID(CollisionManager::ColTypeID id)
{
	assert(id != -1 && "ID is invalid at SetGroupForTypeID");

	// resize if needed
	if ((int)m_colGroups.size() < id + 1)
		m_colGroups.resize((1 + id) * 2, nullptr);

	if (m_colGroups[id] == nullptr)
	{
		m_colGroups[id] = new CollidableGroup(id);
	}
}

CollidableGroup* CollisionManager::GetColGroup(ColTypeID id)
{
	assert((int)m_colGroups.size() > id && "Attempting to get col group that doesn't exist");
	assert(m_colGroups[id] && "col group is null");

	return m_colGroups[id];
}

void CollisionManager::Register(Collidable* co)
{
	CollisionManager::ColTypeID id = CollidableAttorney::TypeID::GetTypeID(co);
	CollidableGroup* colGroup = GetColGroup(id);

	colGroup->Register(co);
}

void CollisionManager::Deregister(Collidable* co)
{
	CollisionManager::ColTypeID id = CollidableAttorney::TypeID::GetTypeID(co);
	CollidableGroup* colGroup = GetColGroup(id);

	colGroup->Deregister(co);
}
