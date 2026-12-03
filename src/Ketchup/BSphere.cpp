#include "BSphere.h"

#include "CollisionVolumeAttorney.h"
#include "ShowBSphereCommand.h"
#include "Visualizer.h"
#include "KMath.h"

BSphere::BSphere()
	: m_center(0, 0, 0), m_radius(0)
{

}

BSphere::~BSphere()
{
}


void BSphere::ComputeData(Model* mod, const Matrix& mat)
{
	float scaleFactor = mat.get(ROW_0).mag();

	float modRad = mod->getRadius();
	Vect modCenter = mod->getCenter();

	m_radius = modRad * scaleFactor;
	m_center = modCenter * mat;
}

Vect BSphere::GetCenter() const
{
	return m_center;
}

float BSphere::GetRadius() const
{
	return m_radius;
}

bool BSphere::IntersectAccept(const CollisionVolume& visitor) const
{
	return CollisionVolumeAttorney::IntersectVisit::Visit(visitor, *this);
}

bool BSphere::IntersectVisit(const BSphere& other) const
{
	return KMath::Intersect(*this, other);
}

bool BSphere::IntersectVisit(const AABB& other) const
{
	return KMath::Intersect(other, *this);
}

bool BSphere::IntersectVisit(const OBB& other) const
{
	//Trace::out("Visit\n");
	return KMath::Intersect(other, *this);
}

void BSphere::DebugView(const Vect& col) const
{
	Visualizer::ShowBSphere(*this, col);
}