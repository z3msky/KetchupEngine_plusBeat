#include "RegistrationBroker.h"
#include "SceneRegistrationCommand.h"

void RegistrationBroker::SubmitCommand(SceneRegistrationCommand* c)
{
	//Trace::out("Broker: Recieved SceneRegistrationCommand\n");
	m_commands.push_back(c);
}

void RegistrationBroker::ExecuteCommands()
{
	SceneRegistrationCommand* c;
	while (m_commands.size() > 0)
	{
		//Trace::out("Broker: TriggerAlarm SceneRegistrationCommand\n");
		c = m_commands.front();
		c->Execute();
		m_commands.pop_front();
	}
}

int RegistrationBroker::NumCommands()
{
	return m_commands.size();
}