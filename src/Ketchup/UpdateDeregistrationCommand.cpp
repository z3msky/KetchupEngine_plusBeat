#include "UpdateDeregistrationCommand.h"
#include "UpdatableAttorney.h"

UpdateDeregistrationCommand::UpdateDeregistrationCommand(Updatable* up)
	: p_up(up)
{
}

void UpdateDeregistrationCommand::Execute()
{
	UpdatableAttorney::Deregister::DeregisterFromScene(p_up);
}