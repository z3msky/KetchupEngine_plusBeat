#include "GameObject.h"
#include "GameObjectDeregistrationCommand.h"
#include "GameObjectRegistrationCommand.h"
#include "SceneManager.h"
#include "SceneAttorney.h"
#include "Scene.h"

GameObject::GameObject()
	: m_regState(RegistrationState::IS_DEREGISTERED)
{
	p_regCmd = new GameObjectRegistrationCommand(this);
	p_deregCmd = new GameObjectDeregistrationCommand(this);
}

GameObject::~GameObject()
{
	delete p_regCmd;
	delete p_deregCmd;
}

void GameObject::SubmitSceneEntry()
{
	assert(m_regState == RegistrationState::IS_DEREGISTERED && "Improper registration state before registration submit");

	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_regCmd);
	m_regState = RegistrationState::PENDING_REGISTRATION;
}

void GameObject::SubmitSceneExit()
{
	if (m_regState == RegistrationState::IS_REGISTERED)
	{
		SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), p_deregCmd);
		m_regState = RegistrationState::PENDING_DEREGISTRATION;
	}
}

void GameObject::privEnterScene()
{
	assert(m_regState == RegistrationState::PENDING_REGISTRATION && "Improper registration state before Entry");

	this->EnterScene();
	m_regState = RegistrationState::IS_REGISTERED;
}

void GameObject::privExitScene()
{
	assert(m_regState == RegistrationState::PENDING_DEREGISTRATION && "Improper registration state before Exit");

	this->ExitScene();
	m_regState = RegistrationState::IS_DEREGISTERED;
}