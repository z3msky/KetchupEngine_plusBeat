#include "Inputable.h"
#include "InputRegistrationCommand.h"
#include "InputDeregistrationCommand.h"
#include "SceneManager.h"
#include "SceneAttorney.h"

Inputable::~Inputable()
{
	for each (RegDataMapPair p in m_regData)
	{
		delete p.second.p_regCmd;
		delete p.second.p_deregCmd;
	}
}

void Inputable::SubmitRegistration(AZUL_KEY k, KeyEvent ev)
{
	privSubmitRegistration(InputKey(k), ev);
}

void Inputable::SubmitRegistration(AZUL_MOUSE m, KeyEvent ev)
{
	privSubmitRegistration(InputKey(m), ev);
}

void Inputable::SubmitDeregistration(AZUL_KEY k, KeyEvent ev)
{
	privSubmitDeregistration(InputKey(k), ev);
}

void Inputable::SubmitDeregistration(AZUL_MOUSE m, KeyEvent ev)
{
	privSubmitDeregistration(InputKey(m), ev);
}

void Inputable::privSubmitRegistration(InputKey k, KeyEvent ev)
{
	RegistrationData& regData = GetRegData(k, ev);
	assert(regData.m_inRegState == RegistrationState::IS_DEREGISTERED && "Improper registration state before registration submit");

	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), regData.p_regCmd);
	regData.m_inRegState = RegistrationState::PENDING_REGISTRATION;
}

void Inputable::privSubmitDeregistration(InputKey k, KeyEvent ev)
{
	RegistrationData& regData = GetRegData(k, ev);
	assert(regData.m_inRegState == RegistrationState::IS_REGISTERED && "Improper registration state before deregistration submit");

	SceneAttorney::RegCmd::SubmitCommand(SceneManager::GetCurrentScene(), regData.p_deregCmd);
	regData.m_inRegState = RegistrationState::PENDING_DEREGISTRATION;
}

void Inputable::RegisterToScene(InputKey k, KeyEvent ev)
{
	RegistrationData& regData = GetRegData(k, ev);
	assert(regData.m_inRegState == RegistrationState::PENDING_REGISTRATION && "Improper registration state before registration");

	SceneAttorney::InputReg::Register(SceneManager::GetCurrentScene(), this, k, ev);
	regData.m_inRegState = RegistrationState::IS_REGISTERED;
}

void Inputable::DeregisterFromScene(InputKey k, KeyEvent ev)
{
	RegistrationData& regData = GetRegData(k, ev);
	assert(regData.m_inRegState == RegistrationState::PENDING_DEREGISTRATION && "Improper registration state before deregistration");

	SceneAttorney::InputReg::Deregister(SceneManager::GetCurrentScene(), this, k, ev);
	regData.m_inRegState = RegistrationState::IS_DEREGISTERED;
}

Inputable::RegistrationData& Inputable::GetRegData(InputKey k, KeyEvent ev)
{
	RegistrationID id = { k, ev };
	RegDataMap::iterator iter = m_regData.find(id);

	if (iter == m_regData.end())
	{
		// if no regData, create one
		iter = m_regData.insert(m_regData.end(), {id, RegistrationData()});

		iter->second.m_inRegState = RegistrationState::IS_DEREGISTERED;
		iter->second.p_regCmd = new InputRegistrationCommand(this, k, ev);
		iter->second.p_deregCmd = new InputDeregistrationCommand(this, k, ev);
	}

	return iter->second;
}

KeyListener::StorageListRef Inputable::GetDeregRef(InputKey k, KeyEvent ev)
{
	return GetRegData(k, ev).m_deregRef;
}

void Inputable::SetDeregRef(InputKey k, KeyEvent ev, KeyListener::StorageListRef ref)
{
	GetRegData(k, ev).m_deregRef = ref;
}