#include "InputRegistrationCommand.h"
#include "InputableAttorney.h"

InputRegistrationCommand::InputRegistrationCommand(Inputable* in, InputKey k, KeyEvent ev)
	: p_in(in), m_key(k), m_event(ev)
{
}

void InputRegistrationCommand::Execute()
{
	InputableAttorney::Register::RegisterToScene(p_in, m_key, m_event);
}