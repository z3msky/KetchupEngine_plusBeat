#ifndef INPUTDEREGISTRATIONCOMMAND_H
#define INPUTDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Inputable.h"
#include "InputKey.h"

class InputDeregistrationCommand : public SceneRegistrationCommand
{
public:

	InputDeregistrationCommand() = delete;
	InputDeregistrationCommand(Inputable* in, InputKey k, KeyEvent ev);
	InputDeregistrationCommand(const InputDeregistrationCommand&) = delete;
	InputDeregistrationCommand& operator = (const InputDeregistrationCommand&) = delete;
	~InputDeregistrationCommand() = default;

	void Execute() override;

private:

	Inputable* p_in;
	InputKey m_key;
	KeyEvent m_event;

};

#endif
