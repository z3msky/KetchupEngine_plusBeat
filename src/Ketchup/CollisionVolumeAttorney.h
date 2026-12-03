#ifndef CollisionVolumeAttorney_H
#define CollisionVolumeAttorney_H

#include "CollisionVolume.h"

class CollisionVolumeAttorney
{
public:

	class Compute
	{
		friend class Collidable;
		static void ComputeData(CollisionVolume* cv, Model* mod, const Matrix& mat) { return cv->ComputeData(mod, mat); };
	};

	class Visualize
	{
		friend class Visualizer;
		static void DebugView(const CollisionVolume& cv, const Vect& col) { cv.DebugView(col); };
	};

	class IntersectAccept
	{
		friend class KMath;
		static bool Accept(const CollisionVolume& acceptor, const CollisionVolume& visitor) { return acceptor.IntersectAccept(visitor); };
	};

	class IntersectVisit
	{
		friend class BSphere;
		friend class AABB;
		friend class OBB;
		static bool Visit(const CollisionVolume& visitor, const BSphere& acceptor) { return visitor.IntersectVisit(acceptor); };
		static bool Visit(const CollisionVolume& visitor, const AABB& acceptor) { return visitor.IntersectVisit(acceptor); };
		static bool Visit(const CollisionVolume& visitor, const OBB& acceptor) { return visitor.IntersectVisit(acceptor); };
	};

};

#endif
