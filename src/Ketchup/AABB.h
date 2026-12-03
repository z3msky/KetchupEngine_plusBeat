#ifndef AABB_H
#define AABB_H

#include "BBox.h"

class AABB;
class BSphere;
class ShowAABBCommand;

class AABB : public BBox
{
public:

	AABB() = delete;
	AABB(Model* model);
	AABB(Vect min, Vect max);
	AABB(const AABB&) = delete;
	AABB& operator = (const AABB&) = delete;
	~AABB();

	void ComputeData(Model* mod, const Matrix& mat) override;

	void Set(const Vect& min, const Vect& max);

	Vect GetMin() const;
	Vect GetMax() const;

	void DebugView(const Vect& col) const override;

private:

	bool IntersectAccept(const CollisionVolume& visitor) const override;
	bool IntersectVisit(const BSphere& other) const override;
	bool IntersectVisit(const AABB& other) const override;
	bool IntersectVisit(const OBB& other) const override;

};

#endif
