#ifndef SceneRegistrationCommand_H
#define SceneRegistrationCommand_H

#include "Command.h"

class SceneRegistrationCommand : public Command 
{
public:

	SceneRegistrationCommand() {};
	SceneRegistrationCommand(const SceneRegistrationCommand&) = delete;
	SceneRegistrationCommand& operator = (const SceneRegistrationCommand&) = delete;
	virtual ~SceneRegistrationCommand() {};

};


#endif
