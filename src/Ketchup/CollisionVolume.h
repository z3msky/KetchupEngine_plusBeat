#ifndef CollisionVolume_H
#define CollisionVolume_H

#include <AzulCore.h>

class Model;
class BSphere;
class AABB;
class OBB;
class VisualizerCommand;

class CollisionVolume
{
public:

	CollisionVolume() = default;
	CollisionVolume(const CollisionVolume&) = delete;
	CollisionVolume& operator = (const CollisionVolume&) = delete;
	virtual ~CollisionVolume() {};

private:

	friend class CollisionVolumeAttorney;

	virtual void ComputeData(Model* mod, const Matrix& mat) = 0;
	virtual void DebugView(const Vect& col) const = 0;

	virtual bool IntersectAccept(const CollisionVolume& visitor) const = 0;
	virtual bool IntersectVisit(const BSphere& acceptor) const = 0;
	virtual bool IntersectVisit(const AABB& acceptor) const = 0;
	virtual bool IntersectVisit(const OBB& acceptor) const = 0;
};

#endif
