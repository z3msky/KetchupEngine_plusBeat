#include "OBB.h"
#include "CollisionVolumeAttorney.h"
#include "ShowOBBCommand.h"
#include "Visualizer.h"
#include "KMath.h"

OBB::OBB(Model* model)
	: BBox(model)
{
}

OBB::~OBB()
{
}

void OBB::ComputeData(Model* mod, const Matrix& mat)
{
	m_world = mat;
	m_modMin = mod->getMinAABB();
	m_modMax = mod->getMaxAABB();

	// For OBB-OBB collision
	m_centerWorld = (m_modMin + m_halfDiagLocal) * m_world;
	m_scaleFacSqr = mat.get(ROW_0).magSqr();
}

const Vect& OBB::GetModelMin() const
{
	return m_modMin;
}

const Vect& OBB::GetModelMax() const
{
	return m_modMax;
}

void OBB::DebugView(const Vect& col) const
{
	Visualizer::ShowOBB(*this, col);
}

bool OBB::IntersectAccept(const CollisionVolume& visitor) const
{
	return CollisionVolumeAttorney::IntersectVisit::Visit(visitor, *this);
}

bool OBB::IntersectVisit(const BSphere& other) const
{
	return KMath::Intersect(*this, other);
}

bool OBB::IntersectVisit(const AABB& other) const
{
	return KMath::Intersect(*this, (const BBox&)other);
}

bool OBB::IntersectVisit(const OBB& other) const
{
	return KMath::Intersect(*this, other);
}