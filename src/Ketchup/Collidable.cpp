#include "Collidable.h"

#include "SceneManager.h"
#include "SceneAttorney.h"

#include "CollisionRegistrationCommand.h"
#include "CollisionDeregistrationCommand.h"

#include "CollisionVolumeAttorney.h"
#include "BSphere.h"
#include "AABB.h"
#include "OBB.h"

Collidable::Collidable()
	: m_colTypeID(-1), m_regState(RegistrationState::IS_DEREGISTERED),
	p_regCmd(new CollisionRegistrationCommand(this)), p_deregCmd(new CollisionDeregistrationCommand(this)),
	p_colModel(nullptr), p_colVol(nullptr)
{
	p_defaultBSphere = new BSphere();
}

Collidable::~Collidable()
{
	delete p_regCmd;
	delete p_deregCmd;
	delete p_defaultBSphere;
	delete p_colVol;
}

const BSphere& Collidable::GetBSphere() const
{
	return *p_defaultBSphere;
}

const CollisionVolume& Collidable::GetCollisionVolume()
{
	return *p_colVol;
}

void Collidable::SetColliderModel(Model* m, VOLUME_TYPE volumeType)
{
	p_colModel = m;

	if (p_colVol) delete p_colVol;

	switch (volumeType)
	{
	case VOLUME_TYPE::BSPHERE:
		p_colVol = new BSphere();
		break;
	case VOLUME_TYPE::AABB:
		p_colVol = new AABB(p_colModel);
		break;
	case VOLUME_TYPE::OBB:
		p_colVol = new OBB(p_colModel);
		break;
	}
}

void Collidable::UpdateCollisionData(const Matrix& m)
{
	CollisionVolumeAttorney::Compute::ComputeData(p_defaultBSphere, p_colModel, m);
	CollisionVolumeAttorney::Compute::ComputeData(p_colVol, p_colModel, m);
}

void Collidable::SubmitRegistration()
{
	assert(m_regState == RegistrationState::IS_DEREGISTERED && "Improper registration state before registration submit");

	//Trace::out("Collidable: Submit Registration SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_regCmd);
	m_regState = RegistrationState::PENDING_REGISTRATION;
}

void Collidable::SubmitDeregistration()
{
	assert(m_regState == RegistrationState::IS_REGISTERED && "Improper registration state before deregistration submit");

	//Trace::out("Collidable: Submit Deregistration SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_deregCmd);
	m_regState = RegistrationState::PENDING_DEREGISTRATION;
}


void Collidable::RegisterToScene()
{
	assert(m_regState == RegistrationState::PENDING_REGISTRATION && "Improper registration state before registration");

	//Trace::out("Collidable: Register\n");
	SceneAttorney::CollisionReg::Register(SceneManager::GetCurrentScene(), this);
	m_regState = RegistrationState::IS_REGISTERED;
}

void Collidable::DeregisterFromScene()
{
	assert(m_regState == RegistrationState::PENDING_DEREGISTRATION && "Improper registration state before deregistration");

	//Trace::out("Collidable: Deregister\n");
	SceneAttorney::CollisionReg::Deregister(SceneManager::GetCurrentScene(), this);
	m_regState = RegistrationState::IS_DEREGISTERED;
}

void Collidable::SetDeregRef(CollidableGroup::CollidableListRef ref)
{
	m_deregRef = ref;
}

CollidableGroup::CollidableListRef Collidable::GetDeregRef()
{
	return m_deregRef;
}

CollisionManager::ColTypeID Collidable::GetTypeID()
{
	assert(m_colTypeID != -1 && "No collidable type ID set. Do SetCollidableGroup() before registering");
	return m_colTypeID;
}