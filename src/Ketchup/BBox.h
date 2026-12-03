#ifndef BBox_H
#define BBox_H

#include "CollisionVolume.h"

class BBox : public CollisionVolume
{
public:

	BBox();
	BBox(Model* model);
	BBox(const BBox&) = delete;
	BBox& operator = (const BBox&) = delete;
	~BBox() = default;

	const Vect& GetWorldCenter() const;
	const Vect& GetLocalHalfDiagonal() const;
	float GetScaleFactorSqr() const;
	const Matrix& GetWorld() const;

protected:

	Vect m_modMin;
	Vect m_modMax;
	Matrix m_world;

	// For OBB-BBox collision
	Vect m_halfDiagLocal;
	Vect m_centerWorld;
	float m_scaleFacSqr;

};

#endif
