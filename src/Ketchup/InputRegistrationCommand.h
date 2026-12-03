#ifndef INPUTREGISTRATIONCOMMAND_H
#define INPUTREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Inputable.h"
#include "InputKey.h"

class InputRegistrationCommand : public SceneRegistrationCommand
{
public:

	InputRegistrationCommand() = delete;
	InputRegistrationCommand(Inputable* in, InputKey k, KeyEvent ev);
	InputRegistrationCommand(const InputRegistrationCommand&) = delete;
	InputRegistrationCommand& operator = (const InputRegistrationCommand&) = delete;
	~InputRegistrationCommand() = default;

	void Execute() override;

private:

	Inputable* p_in;
	InputKey m_key;
	KeyEvent m_event;

};

#endif
