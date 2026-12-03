#ifndef UPDATEREGISTRATIONCOMMAND_H
#define UPDATEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Updatable.h"

class UpdateRegistrationCommand : public SceneRegistrationCommand
{
public:

	UpdateRegistrationCommand() = delete;
	UpdateRegistrationCommand(Updatable* up);
	UpdateRegistrationCommand(const UpdateRegistrationCommand&) = delete;
	UpdateRegistrationCommand& operator = (const UpdateRegistrationCommand&) = delete;
	~UpdateRegistrationCommand() = default;

	void Execute() override;

private:

	Updatable* p_up;

};

#endif
