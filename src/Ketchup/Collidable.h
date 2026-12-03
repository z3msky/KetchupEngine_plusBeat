#ifndef Collidable_H
#define Collidable_H

#include "RegistrationState.h"
#include "CollidableGroup.h"
#include "SceneAttorney.h"

class CollisionVolume;
class BSphere;
class Model;
class CollisionRegistrationCommand;
class CollisionDeregistrationCommand;

class Collidable
{
public:

	enum class VOLUME_TYPE { BSPHERE, AABB, OBB };

	Collidable();
	Collidable(const Collidable&) = delete;
	Collidable& operator = (const Collidable&) = delete;
	virtual ~Collidable();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit collision registration to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitRegistration();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit collision deregistration from the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitDeregistration();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns a const reference to the Collidable default BSphere. </summary>
	///
	/// <remarks>	Haru, 5/3/2023. </remarks>
	/// 
	/// <returns>	A const reference to the Collidable default BSphere.	</returns>
	///
	////////////////////////////////////////////////////////////////////////////////////////////////////
	const BSphere& GetBSphere() const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets a const reference to the Collidable's BSphere. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	The BSphere. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	const CollisionVolume& GetCollisionVolume();

protected:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the Collidable's collider model. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="m">	A pointer to the Model to use as a collider model. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SetColliderModel(Model* m, VOLUME_TYPE volumeType);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Updates the collision data using the transform m </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <param name="m">	A uniform scaled world transform </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void UpdateCollisionData(const Matrix& m);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets collidable group. </summary>
	///
	/// <typeparam name="C">	The CollidableGroup to set this Collidable to. </typeparam>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	template <typename C>
	void SetCollidableGroup()
	{
		m_colTypeID = SceneAttorney::CollisionReg::GetCollisionManager()->GetTypeID<C>();
	}

private:

	CollisionManager::ColTypeID m_colTypeID;

	RegistrationState m_regState;
	CollisionRegistrationCommand* p_regCmd;
	CollisionDeregistrationCommand* p_deregCmd;
	CollidableGroup::CollidableListRef m_deregRef;

	// Collision tests
	Model* p_colModel;
	BSphere* p_defaultBSphere;
	CollisionVolume* p_colVol;

	// Attorney Access
	friend class CollidableAttorney;

	CollisionManager::ColTypeID GetTypeID();

	void RegisterToScene();
	void DeregisterFromScene();

	void SetDeregRef(CollidableGroup::CollidableListRef ref);
	CollidableGroup::CollidableListRef GetDeregRef();

};

#endif