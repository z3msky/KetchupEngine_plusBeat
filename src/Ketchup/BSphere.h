#ifndef BSphere_H
#define BSphere_H

#include "CollisionVolume.h"

class BSphere;
class ShowBSphereCommand;

class BSphere : public CollisionVolume
{
public:

	BSphere();
	BSphere(const BSphere&) = delete;
	BSphere& operator = (const BSphere&) = delete;
	~BSphere();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the center of the BSphere. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	The center. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Vect GetCenter() const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the radius of the BSphere. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	The radius. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	float GetRadius() const;

	void DebugView(const Vect& col) const override;

	void ComputeData(Model* mod, const Matrix& mat) override;

private:

	Vect m_center;
	float m_radius;

	bool IntersectAccept(const CollisionVolume& visitor) const override;
	bool IntersectVisit(const BSphere& other) const override;
	bool IntersectVisit(const AABB& other) const override;
	bool IntersectVisit(const OBB& other) const override;

};

#endif
