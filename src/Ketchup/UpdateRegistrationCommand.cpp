#include "UpdateRegistrationCommand.h"
#include "UpdatableAttorney.h"

UpdateRegistrationCommand::UpdateRegistrationCommand(Updatable* up)
	: p_up(up)
{
}

void UpdateRegistrationCommand::Execute()
{
	UpdatableAttorney::Register::RegisterToScene(p_up);
}