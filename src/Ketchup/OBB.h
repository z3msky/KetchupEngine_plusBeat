#ifndef OBB_H
#define OBB_H

#include "BBox.h"

class AABB;
class BSphere;
class ShowOBBCommand;
class Model;

class OBB : public BBox
{
public:

	OBB() = delete;
	OBB(Model* model);
	OBB(const OBB&) = delete;
	OBB& operator = (const OBB&) = delete;
	~OBB();

	void ComputeData(Model* mod, const Matrix& mat) override;

	const Vect& GetModelMin() const;
	const Vect& GetModelMax() const;

	void DebugView(const Vect& col) const override;

private:

	bool IntersectAccept(const CollisionVolume& visitor) const override;
	bool IntersectVisit(const BSphere& other) const override;
	bool IntersectVisit(const AABB& other) const override;
	bool IntersectVisit(const OBB& other) const override;

};

#endif
