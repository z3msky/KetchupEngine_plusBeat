#ifndef REGISTRATIONBROKER_H
#define REGISTRATIONBROKER_H

#include <list>

class SceneRegistrationCommand;

class RegistrationBroker
{
public:

	using CommandList = std::list<SceneRegistrationCommand*>;

	RegistrationBroker() = default;
	RegistrationBroker(const RegistrationBroker&) = delete;
	RegistrationBroker& operator = (const RegistrationBroker&) = delete;
	~RegistrationBroker() = default;

	void SubmitCommand(SceneRegistrationCommand* c);
	void ExecuteCommands();
	int NumCommands();

private:

	CommandList m_commands;
};


#endif