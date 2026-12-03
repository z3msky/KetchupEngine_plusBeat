#include "AABB.h"
#include "CollisionVolumeAttorney.h"
#include "ShowAABBCommand.h"
#include "Visualizer.h"
#include "KMath.h"

AABB::AABB(Model* model)
	: BBox(model)
{
}

AABB::AABB(Vect min, Vect max)
{
	m_modMin = min;
	m_modMax = max;

	m_halfDiagLocal = 0.5f * (m_modMax - m_modMin);
	m_centerWorld = (m_modMin + m_halfDiagLocal);
	m_scaleFacSqr = 1;
}

AABB::~AABB()
{
}


void AABB::ComputeData(Model* mod, const Matrix& mat)
{
	Vect* points = mod->getVectList();
	int nPoints = mod->getVectNum();

	m_modMin = points[0] * mat;
	m_modMax = points[0] * mat;
	Vect worldPoint;

	for (int i = 1; i < nPoints; i++)
	{
		worldPoint = points[i] * mat;

		if (worldPoint.X() < m_modMin.X()) m_modMin.X() = worldPoint.X();
		if (worldPoint.Y() < m_modMin.Y()) m_modMin.Y() = worldPoint.Y();
		if (worldPoint.Z() < m_modMin.Z()) m_modMin.Z() = worldPoint.Z();

		if (worldPoint.X() > m_modMax.X()) m_modMax.X() = worldPoint.X();
		if (worldPoint.Y() > m_modMax.Y()) m_modMax.Y() = worldPoint.Y();
		if (worldPoint.Z() > m_modMax.Z()) m_modMax.Z() = worldPoint.Z();
	}

	// For OBB-OBB collision
	m_halfDiagLocal = 0.5f * (m_modMax - m_modMin);
	m_centerWorld = (m_modMin + m_halfDiagLocal);
	m_scaleFacSqr = mat.get(ROW_0).magSqr();
}

void AABB::Set(const Vect& min, const Vect& max)
{
	m_modMin = min;
	m_modMax = max;
}

Vect AABB::GetMin() const
{
	return m_modMin;
}

Vect AABB::GetMax() const
{
	return m_modMax;
}

bool AABB::IntersectAccept(const CollisionVolume& visitor) const
{
	return CollisionVolumeAttorney::IntersectVisit::Visit(visitor, *this);
}

bool AABB::IntersectVisit(const BSphere& other) const
{
	return KMath::Intersect(*this, other);
}

bool AABB::IntersectVisit(const AABB& other) const
{
	return KMath::Intersect(*this, other);
}

bool AABB::IntersectVisit(const OBB& other) const
{

	BBox* bb = (BBox*)this;
	return KMath::Intersect(other, *bb);
}

void AABB::DebugView(const Vect& col) const
{
	Visualizer::ShowAABB(*this, col);
}