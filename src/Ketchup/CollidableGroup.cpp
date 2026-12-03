#include "CollidableGroup.h"
#include "CollidableAttorney.h"
#include "Collidable.h"
#include "BSphere.h"

CollidableGroup::CollidableGroup(CollisionManager::ColTypeID id)
	: m_id(id), m_groupAABB(Vect(0, 0, 0), Vect(0, 0, 0))
{

}

const AABB& CollidableGroup::GetGroupAABB()
{
	if (m_collidables.size() > 0)
	{
		Collidable* col = *m_collidables.begin();

		Vect center = col->GetBSphere().GetCenter();
		Vect offset(col->GetBSphere().GetRadius(), col->GetBSphere().GetRadius(), col->GetBSphere().GetRadius());
		Vect gMin = center - offset;
		Vect gMax = center + offset;

		for (auto it = m_collidables.begin(); it != m_collidables.end(); it++)
		{
			col = *it;
			const BSphere& colBS = col->GetBSphere();

			center = colBS.GetCenter();
			offset = Vect(colBS.GetRadius(), colBS.GetRadius(), colBS.GetRadius());
			Vect colMin = center - offset;
			Vect colMax = center + offset;

			if (colMin.X() < gMin.X()) gMin.X() = colMin.X();
			if (colMin.Y() < gMin.Y()) gMin.Y() = colMin.Y();
			if (colMin.Z() < gMin.Z()) gMin.Z() = colMin.Z();
			if (colMax.X() > gMax.X()) gMax.X() = colMax.X();
			if (colMax.Y() > gMax.Y()) gMax.Y() = colMax.Y();
			if (colMax.Z() > gMax.Z()) gMax.Z() = colMax.Z();
		}

		m_groupAABB.Set(gMin, gMax);
	}

	return m_groupAABB;
}

void CollidableGroup::Register(Collidable* co)
{
	CollidableListRef ref = m_collidables.insert(m_collidables.end(), co);
	CollidableAttorney::DeregRef::SetDeregRef(co, ref);

	//Trace::out("Registered to col group %d. size: %d\n", m_id, m_collidables.size());
}

void CollidableGroup::Deregister(Collidable* co)
{
	CollidableListRef ref = CollidableAttorney::DeregRef::GetDeregRef(co);
	m_collidables.erase(ref);

	//Trace::out("Deregistered from col group %d. size: %d\n", m_id, m_collidables.size());
}

CollidableGroup::CollidableList& CollidableGroup::GetCollidableList()
{
	return m_collidables;
}

CollisionManager::ColTypeID CollidableGroup::GetTypeID()
{
	return m_id;
}