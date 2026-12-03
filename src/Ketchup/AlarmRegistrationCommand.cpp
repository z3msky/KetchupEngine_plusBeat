#include "AlarmRegistrationCommand.h"
#include "AlarmAttorney.h"

AlarmRegistrationCommand::AlarmRegistrationCommand(Alarm* al)
	: p_al(al), m_sec(0.0f)
{
}

void AlarmRegistrationCommand::SetTimeInSec(float sec)
{
	m_sec = sec;
}


void AlarmRegistrationCommand::Execute()
{
	assert(m_sec > 0.0f);
	AlarmAttorney::Registration::RegisterToScene(p_al, m_sec);
}