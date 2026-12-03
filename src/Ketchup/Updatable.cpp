#include "Updatable.h"
#include "SceneManager.h"
#include "SceneAttorney.h"
#include "UpdateRegistrationCommand.h"
#include "UpdateDeregistrationCommand.h"

Updatable::Updatable()
	: m_upRegState(RegistrationState::IS_DEREGISTERED), m_deregRef(), 
	  p_regCmd(new UpdateRegistrationCommand(this)), p_deregCmd(new UpdateDeregistrationCommand(this))
{
}

Updatable::~Updatable()
{
	delete p_regCmd;
	delete p_deregCmd;
}

void Updatable::SubmitRegistration()
{
	assert(m_upRegState == RegistrationState::IS_DEREGISTERED && "Improper registration state before registration submit");

	//Trace::out("Updatable: Submit DeregRef SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_regCmd);
	m_upRegState = RegistrationState::PENDING_REGISTRATION;
}

void Updatable::SubmitDeregistration()
{
	assert(m_upRegState == RegistrationState::IS_REGISTERED && "Improper registration state before deregistration submit");
	
	//Trace::out("Updatable: Submit Deregistration SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_deregCmd);
	m_upRegState = RegistrationState::PENDING_DEREGISTRATION;
}


void Updatable::RegisterToScene()
{
	assert(m_upRegState == RegistrationState::PENDING_REGISTRATION && "Improper registration state before registration");

	//Trace::out("Updatable: Register\n");
	SceneAttorney::UpdateReg::Register(SceneManager::GetCurrentScene(), this);
	m_upRegState = RegistrationState::IS_REGISTERED;
}

void Updatable::DeregisterFromScene()
{
	assert(m_upRegState == RegistrationState::PENDING_DEREGISTRATION && "Improper registration state before deregistration");

	//Trace::out("Updatable: Deregister\n");
	SceneAttorney::UpdateReg::Deregister(SceneManager::GetCurrentScene(), this);
	m_upRegState = RegistrationState::IS_DEREGISTERED;
}

UpdatableManager::StorageListRef Updatable::GetDeregRef()
{
	return m_deregRef;
}

void Updatable::SetDeregRef(UpdatableManager::StorageListRef ref)
{
	m_deregRef = ref;
}