#ifndef KMath_H
#define KMath_H

#include "AzulCore.h"

class CollisionVolume;
class BSphere;
class AABB;
class BBox;
class OBB;
class Line;
class Plane;
struct SATAxes;

class KMath
{
public:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets intersection point between a Line and a Plane. </summary>
	///
	/// <remarks>	Haru, 6/3/2023. </remarks>
	///
	/// <param name="plane"> The Plane to test. </param>
	/// <param name="line"> The Line to test. </param>
	/// <param name="out"> The output Vector for the intersection point if they intersect. </param>
	///
	/// <returns>	True if they intersect, false if not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool IntersectionPoint(const Plane& plane, const Line& line, Vect& out);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns minimum and maximum point in array of points. </summary>
	///
	/// <remarks>	Haru, 5/3/2023. </remarks>
	///
	/// <param name="min"> Output for min. </param>
	/// <param name="max"> Output for max. </param>
	/// <param name="points">	Array of points. </param>
	/// <param name="count"> Size of the array. </param>
	///
	/// <returns>	The minimum float in vals. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void MinMaxPoints(Vect& min, Vect& max, const Vect* points, int count);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Clamps a float to an interval. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="val">	Value to clamp. </param>
	/// <param name="max">	Maximum value of interval to clamp to. </param>
	/// <param name="min">	Minimum value of interval to clamp to. </param>
	///
	/// <returns>	The closest value to val within the interval [min,max]. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float Clamp(float val, float min, float max);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Clamps a point to be within an AABB. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="point">	Point to clamp. </param>
	/// <param name="aabbMax">	Maximum point of AABB to clamp to. </param>
	/// <param name="aabbMin">	Minimum point of AABB to clamp to. </param>
	///
	/// <returns>	The closest point to point within the AABB defined by aabbMin and aabbMax. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Vect ClampPointToAABB(const Vect& point, const Vect& aabbMin, const Vect& aabbMax);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Overlap test two float intervals. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="aMin">	Minimum value of interval A. </param>
	/// <param name="aMax">	Maximum value of interval A. </param>
	/// <param name="bMin">	Minimum value of interval B. </param>
	/// <param name="bMax">	Maximum value of interval B. </param>
	///
	/// <returns>	True if they overlap, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool IntervalOverlap(float aMin, float aMax, float bMin, float bMax);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Transform a point to model space. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="point">	The point to transform. </param>
	/// <param name="world">	World matrix of model whose space the point is transformed into. </param>
	///
	/// <returns>	The transformed point. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Vect PointToModelSpace(const Vect& point, const Matrix& world);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Get axes for SAT on two BBox. </summary>
	///
	/// <remarks>	Haru, 6/3/2023. </remarks>
	///
	/// <param name="A">		One of the two BBox. </param>
	/// <param name="B">		One of the two BBox. </param>
	/// <param name="axesStruct">	SATAxes struct to fill. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void GetSATAxes(const BBox& A, const BBox& B, SATAxes& axesStruct);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Test if a separating plane exists between two BBox on an axis. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="v">		The axis on which to test overlap. </param>
	/// <param name="A">		The BBox. </param>
	/// <param name="B">		The other BBox. </param>
	/// 
	/// <returns>	True if separating plane exists, false if not. </returns>
	/// 
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool SeparatingPlaneExists(const Vect& v, const BBox& A, const BBox& B);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets length of max halfdiag projection on axis. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="v">		The axis on which to project. </param>
	/// <param name="bb">		The BBox. </param>
	/// 
	/// <returns>	The max projection length </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float MaxBBoxProj(const Vect& v, const BBox& bb);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Length of v projected onto w. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="v">		The vector to project onto w. </param>
	/// <param name="w">		The vector to project v onto </param>
	///
	/// <returns>	The length of the projected vector. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float ProjectionLen(const Vect& v, const Vect& w);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Projects v onto w. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="v">		The vector to project onto w. </param>
	/// <param name="w">		The vector to project v onto </param>
	///
	/// <returns>	The projected vector. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Vect Projection(const Vect& v, const Vect& w);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test two CollisionVolume. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="A">	An CollisionVolume to process. </param>
	/// <param name="B">	An CollisionVolume to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const CollisionVolume& A, const CollisionVolume& B);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test two BSphere. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="A">	A BSphere to process. </param>
	/// <param name="B">	A BSphere to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const BSphere& A, const BSphere& B);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test BSphere with Point in space. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="bsphere">	The BSphere to process. </param>
	/// <param name="point">	The position of the point to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const BSphere& bsphere, const Vect& point);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test two AABB. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="A">	An AABB to process. </param>
	/// <param name="B">	An AABB to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const AABB& A, const AABB& B);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test AABB with BSphere. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="aabb">	An AABB to process. </param>
	/// <param name="bsphere">	A BSphere to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const AABB& aabb, const BSphere& bsphere);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test OBB with BSphere. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="obb">	An OBB to process. </param>
	/// <param name="bsphere">	A BSphere to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const OBB& obb, const BSphere& bsphere);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Intersection test two OBB. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="obb">	An OBB to process. </param>
	/// <param name="bbox">	A Bounding Box to process. </param>
	///
	/// <returns>	True if they intersect, false not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static bool Intersect(const OBB& obb, const BBox& bbox);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Lerp between two floats by t. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="from">	Value from which to interpolate. </param>
	/// <param name="to">  	Value to interpolate towards. </param>
	/// <param name="t">   	T value for Lerp. </param>
	///
	/// <returns>	Interpolated float between from and to by t. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float Lerp(float from, float to, float t);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Generates continuous noise and returns the value at t. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="seed">  	The seed. </param>
	/// <param name="repeat">	How long before it repeats. </param>
	/// <param name="t">	 	T value. </param>
	///
	/// <returns>	A float. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float CubicPerlin1D(unsigned int seed, int repeat, float t);

	static Vect garbage;

};

#endif
