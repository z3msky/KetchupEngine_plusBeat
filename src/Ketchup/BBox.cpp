#include "BBox.h"

BBox::BBox()
	: m_world(IDENTITY), m_scaleFacSqr(0)
{
}

BBox::BBox(Model* model)
	: m_world(IDENTITY), m_scaleFacSqr(0)
{
	m_halfDiagLocal = 0.5f * (model->getMaxAABB() - model->getMinAABB());
}

const Matrix& BBox::GetWorld() const
{
	return m_world;
}

const Vect& BBox::GetLocalHalfDiagonal() const
{
	return m_halfDiagLocal;
}

const Vect& BBox::GetWorldCenter() const
{
	return m_centerWorld;
}

float BBox::GetScaleFactorSqr() const
{
	return m_scaleFacSqr;
}