#ifndef UPDATABLE_H
#define UPDATABLE_H

#include "RegistrationState.h"
#include "UpdatableManager.h"

class UpdateRegistrationCommand;
class UpdateDeregistrationCommand;

class Updatable
{
public:

	Updatable();
	Updatable(const Updatable&) = delete;
	Updatable& operator = (const Updatable&) = delete;
	virtual ~Updatable();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Updates this Updatable. User should override this method as necessary. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Update() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit update registration to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitRegistration();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit update deregistration from the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitDeregistration();
	

private:

	// info for manager registration
	RegistrationState m_upRegState;
	UpdatableManager::StorageListRef m_deregRef;
	
	UpdateRegistrationCommand* p_regCmd;
	UpdateDeregistrationCommand* p_deregCmd;

	// Attorney Access
	friend class UpdatableAttorney;
	UpdatableManager::StorageListRef GetDeregRef();
	void SetDeregRef(UpdatableManager::StorageListRef ref);
	void RegisterToScene();
	void DeregisterFromScene();
};

#endif