#ifndef UPDATEDEREGISTRATIONCOMMAND_H
#define UPDATEDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Updatable.h"

class UpdateDeregistrationCommand : public SceneRegistrationCommand
{
public:

	UpdateDeregistrationCommand() = delete;
	UpdateDeregistrationCommand(Updatable* up);
	UpdateDeregistrationCommand(const UpdateDeregistrationCommand&) = delete;
	UpdateDeregistrationCommand& operator = (const UpdateDeregistrationCommand&) = delete;
	~UpdateDeregistrationCommand() = default;

	void Execute() override;

private:

	Updatable* p_up;

};

#endif
