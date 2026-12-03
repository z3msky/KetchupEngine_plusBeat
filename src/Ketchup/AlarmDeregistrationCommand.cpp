#include "AlarmDeregistrationCommand.h"
#include "AlarmAttorney.h"

AlarmDeregistrationCommand::AlarmDeregistrationCommand(Alarm* al)
	: p_al(al)
{
}

void AlarmDeregistrationCommand::Execute()
{
	AlarmAttorney::Registration::DeregisterFromScene(p_al);
}