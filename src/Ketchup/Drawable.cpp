#include "Drawable.h"
#include "SceneManager.h"
#include "SceneAttorney.h"
#include "DrawRegistrationCommand.h"
#include "DrawDeregistrationCommand.h"

Drawable::Drawable()
	: m_drRegState(RegistrationState::IS_DEREGISTERED), m_deregRef(),
	  p_regCmd(new DrawRegistrationCommand(this)), p_deregCmd(new DrawDeregistrationCommand(this))
{
}

Drawable::~Drawable()
{
	delete p_regCmd;
	delete p_deregCmd;
}

void Drawable::SubmitRegistration()
{
	assert(m_drRegState == RegistrationState::IS_DEREGISTERED && "Improper registration state before registration submit");

	//Trace::out("Drawable: Submit DeregRef SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_regCmd);
	m_drRegState = RegistrationState::PENDING_REGISTRATION;
}

void Drawable::SubmitDeregistration()
{
	assert(m_drRegState == RegistrationState::IS_REGISTERED && "Improper registration state before deregistration submit");

	//Trace::out("Drawable: Submit Deregistration SceneRegistrationCommand\n");
	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_deregCmd);
	m_drRegState = RegistrationState::PENDING_DEREGISTRATION;
}


void Drawable::RegisterToScene()
{
	assert(m_drRegState == RegistrationState::PENDING_REGISTRATION && "Improper registration state before registration");

	//Trace::out("Drawable: Register\n");
	SceneAttorney::DrawReg::Register(SceneManager::GetCurrentScene(), this);
	m_drRegState = RegistrationState::IS_REGISTERED;
}

void Drawable::DeregisterFromScene()
{
	assert(m_drRegState == RegistrationState::PENDING_DEREGISTRATION && "Improper registration state before deregistration");

	//Trace::out("Drawable: Deregister\n");
	SceneAttorney::DrawReg::Deregister(SceneManager::GetCurrentScene(), this);
	m_drRegState = RegistrationState::IS_DEREGISTERED;
}

DrawableManager::StorageListRef Drawable::GetDeregRef()
{
	return m_deregRef;
}

void Drawable::SetDeregRef(DrawableManager::StorageListRef ref)
{
	m_deregRef = ref;
}