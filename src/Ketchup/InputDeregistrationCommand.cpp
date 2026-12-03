#include "InputDeregistrationCommand.h"
#include "InputableAttorney.h"

InputDeregistrationCommand::InputDeregistrationCommand(Inputable* in, InputKey k, KeyEvent ev)
	: p_in(in), m_key(k), m_event(ev)
{
}

void InputDeregistrationCommand::Execute()
{
	InputableAttorney::Deregister::DeregisterFromScene(p_in, m_key, m_event);
}