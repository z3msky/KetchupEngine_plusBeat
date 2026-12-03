#include "KMath.h"
#include "Ketchup.h"
#include "SceneManager.h"
#include "Scene.h"
#include "VectApp.h"
#include "Visualizer.h"

#include "CollisionVolumeAttorney.h"
#include "BSphere.h"
#include "AABB.h"
#include "OBB.h"
#include "Camera.h"
#include "Line.h"
#include "Plane.h"
#include "SATAxes.h"
#include "Line.h"


bool KMath::IntervalOverlap(float aMin, float aMax, float bMin, float bMax)
{
	if (aMax < bMin || bMax < aMin) return false;
	else return true;
}

void KMath::MinMaxPoints(Vect& min, Vect& max, const Vect* points, int count)
{
	assert(count > 0);
	min = points[0];
	max = points[0];

	if (count == 1)
		return;

	for (int i = 1; i < count; i++)
	{
		if (points[i].X() > max.X()) max.X() = points[i].X();
		if (points[i].Y() > max.Y()) max.Y() = points[i].Y();
		if (points[i].Z() > max.Z()) max.Z() = points[i].Z();

		if (points[i].X() < min.X()) min.X() = points[i].X();
		if (points[i].Y() < min.Y()) min.Y() = points[i].Y();
		if (points[i].Z() < min.Z()) min.Z() = points[i].Z();
	}
}

float KMath::Clamp(float val, float min, float max)
{
	float out = val;

	if (val > max) out = max;
	if (val < min) out = min;

	return out;
}

Vect KMath::ClampPointToAABB(const Vect& point, const Vect& aabbMin, const Vect& aabbMax)
{
	Vect out;

	out.X() = Clamp(point.X(), aabbMin.X(), aabbMax.X());
	out.Y() = Clamp(point.Y(), aabbMin.Y(), aabbMax.Y());
	out.Z() = Clamp(point.Z(), aabbMin.Z(), aabbMax.Z());

	return out;
}

Vect KMath::PointToModelSpace(const Vect& point, const Matrix& world)
{
	Matrix inv = world.getInv();
	return point * inv;
}

float KMath::ProjectionLen(const Vect& v, const Vect& w)
{
	return Projection(v, w).mag();
}

Vect KMath::Projection(const Vect& v, const Vect& w)
{
	return (v.dot(w) / w.dot(w)) * w;
}

bool KMath::IntersectionPoint(const Plane& plane, const Line& line, Vect& out)
{
	Vect p0 = plane.GetPoint();
	Vect n = plane.GetNormal();
	Vect s = line.GetPoint();
	Vect v = line.GetDirection();

	// Test point parallel to plane
	if (fabsf(v.dot(n)) <= FLT_EPSILON) return false;

	// Otherwise, calculate intersect
	float t = (p0 - s).dot(n) / v.dot(n);
	out = s + (t * v);

	return true;
}

bool KMath::Intersect(const CollisionVolume& A, const CollisionVolume& B)
{
	return CollisionVolumeAttorney::IntersectAccept::Accept(A, B);
}

bool KMath::Intersect(const AABB& A, const AABB& B)
{
	bool collide = true;

	Vect aMax = A.GetMax();
	Vect aMin = A.GetMin();
	Vect bMax = B.GetMax();
	Vect bMin = B.GetMin();

	if (!IntervalOverlap(aMin.X(), aMax.X(), bMin.X(), bMax.X())) collide = false;
	else if (!IntervalOverlap(aMin.Y(), aMax.Y(), bMin.Y(), bMax.Y())) collide = false;
	else if (!IntervalOverlap(aMin.Z(), aMax.Z(), bMin.Z(), bMax.Z())) collide = false;

	return collide;
}

bool KMath::Intersect(const BSphere& A, const BSphere& B)
{
	Vect centerToCenter = A.GetCenter() - B.GetCenter();
	float centerDist = centerToCenter.magSqr();

	float radSum = A.GetRadius() + B.GetRadius();
	radSum *= radSum;

	return centerDist <= radSum;
}

bool KMath::Intersect(const BSphere& bsphere, const Vect& point)
{
	Vect center = bsphere.GetCenter();
	float dist = (center - point).mag();

	return dist <= bsphere.GetRadius();
}

bool KMath::Intersect(const AABB& aabb, const BSphere& bsphere)
{
	Vect clampedCenter = ClampPointToAABB(bsphere.GetCenter(), aabb.GetMin(), aabb.GetMax());
	//Visualizer::ShowPoint(clampedCenter, 0.05f);

	return Intersect(bsphere, clampedCenter);
}

bool KMath::Intersect(const OBB& obb, const BSphere& bsphere)
{
	Matrix wInv = obb.GetWorld().getInv();
	Vect modCenter = bsphere.GetCenter() * wInv;
	Vect clampedInModSpace = ClampPointToAABB(modCenter, obb.GetModelMin(), obb.GetModelMax());
	Vect worldClamped = clampedInModSpace * obb.GetWorld();
	//Visualizer::ShowPoint(worldClamped, 0.05f);

	return Intersect(bsphere, worldClamped);
}

bool KMath::Intersect(const OBB& obb, const BBox& bbox)
{
	SATAxes axes;
	GetSATAxes(obb, bbox, axes);
	
	for (int i = 0; i < 3; i++)
	{
		if (SeparatingPlaneExists(axes.faceNormalsA[i], obb, bbox)) return false;
	}

	for (int i = 0; i < 3; i++)
	{
		if (SeparatingPlaneExists(axes.faceNormalsB[i], obb, bbox)) return false;
	}

	for (int i = 0; i < 9; i++)
	{
		if (SeparatingPlaneExists(axes.crosses[i], obb, bbox)) return false;
	}

	return true;
}

void KMath::GetSATAxes(const BBox& A, const BBox& B, SATAxes& axesStruct)
{
	Matrix aWorld = A.GetWorld();
	Matrix bWorld = B.GetWorld();

	axesStruct.faceNormalsA[0] = aWorld.get(ROW_0);
	axesStruct.faceNormalsA[1] = aWorld.get(ROW_1);
	axesStruct.faceNormalsA[2] = aWorld.get(ROW_2);

	axesStruct.faceNormalsB[0] = bWorld.get(ROW_0);
	axesStruct.faceNormalsB[1] = bWorld.get(ROW_1);
	axesStruct.faceNormalsB[2] = bWorld.get(ROW_2);

	axesStruct.crosses[0] = axesStruct.faceNormalsA[0].cross(axesStruct.faceNormalsB[0]);
	axesStruct.crosses[1] = axesStruct.faceNormalsA[0].cross(axesStruct.faceNormalsB[1]);
	axesStruct.crosses[2] = axesStruct.faceNormalsA[0].cross(axesStruct.faceNormalsB[2]);
	axesStruct.crosses[3] = axesStruct.faceNormalsA[1].cross(axesStruct.faceNormalsB[0]);
	axesStruct.crosses[4] = axesStruct.faceNormalsA[1].cross(axesStruct.faceNormalsB[1]);
	axesStruct.crosses[5] = axesStruct.faceNormalsA[1].cross(axesStruct.faceNormalsB[2]);
	axesStruct.crosses[6] = axesStruct.faceNormalsA[2].cross(axesStruct.faceNormalsB[0]);
	axesStruct.crosses[7] = axesStruct.faceNormalsA[2].cross(axesStruct.faceNormalsB[1]);
	axesStruct.crosses[8] = axesStruct.faceNormalsA[2].cross(axesStruct.faceNormalsB[2]);
}

float KMath::MaxBBoxProj(const Vect& v, const BBox& bb)
{
	Vect halfDiagLocal = bb.GetLocalHalfDiagonal();
	Matrix world = bb.GetWorld();
	Matrix worldInv = world.getInv();
	
	Vect vPrime = v * worldInv;
	float a = halfDiagLocal.X();
	float b = halfDiagLocal.Y();
	float c = halfDiagLocal.Z();
	
	float projMax = (fabsf(vPrime.X() * a) + fabsf(vPrime.Y() * b) + fabsf(vPrime.Z() * c)) / v.mag();

	return bb.GetScaleFactorSqr() * projMax;
}

bool KMath::SeparatingPlaneExists(const Vect& v, const BBox& A, const BBox& B)
{
	if (v.magSqr() < FLT_EPSILON)
	{
		//Trace::out("Trivial no-separating-plane.\n");
		return false;
	}

	Vect C1 = A.GetWorldCenter();
	Vect C2 = B.GetWorldCenter();
	float D;
	float rho1;
	float rho2;

	D = ProjectionLen(C2 - C1, v);
	rho1 = MaxBBoxProj(v, A);
	rho2 = MaxBBoxProj(v, B);

	// Separating plane exists
	if (D > (rho1 + rho2)) return true;

	// Otherwise false
	return false;
}

float KMath::Lerp(float from, float to, float t)
{
	return (t * to) + (1 - t) * from;
}

float KMath::CubicPerlin1D(unsigned int seed, int repeat, float t)
{
	// https://jameshfisher.com/2017/10/15/1bMax-perlin-noise/

	srand(seed);

	// x is t but it loops around to 0 at repeat
	float x = fmodf(t, (float)repeat);
	
	// generate t tangent lines
	float* slopeAt = new float[repeat];
	for (int i = 0; i < repeat; i++)
	{
		slopeAt[i] = (float)rand() / (float)RAND_MAX * 2.0f;
	}

	int lo = (int)x;
	int hi = lo + 1;
	if (hi >= repeat - 1) hi = 0;

	float dist = x - (float) lo;

	float loSlope = slopeAt[lo];
	float hiSlope = slopeAt[hi];

	float loPos = loSlope * dist;
	float hiPos = -hiSlope * (1.0f - dist);

	float u = dist * dist * (3.0f - 2.0f * dist);
	float output = (loPos * (1 - u)) + (hiPos * u);  // interpolate

	delete[] slopeAt;
	return output;
}