#ifndef ALARMREGISTRATIONCOMMAND_H
#define ALARMREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"

class Alarm;

class AlarmRegistrationCommand : public SceneRegistrationCommand
{
public:

	AlarmRegistrationCommand() = delete;
	AlarmRegistrationCommand(Alarm* al);
	AlarmRegistrationCommand(const AlarmRegistrationCommand&) = delete;
	AlarmRegistrationCommand& operator = (const AlarmRegistrationCommand&) = delete;
	~AlarmRegistrationCommand() = default;

	void SetTimeInSec(float sec);
	void Execute() override;

private:

	Alarm* p_al;
	float m_sec;

};

#endif
