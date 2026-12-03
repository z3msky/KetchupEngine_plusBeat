#ifndef ALARMDEREGISTRATIONCOMMAND_H
#define ALARMDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"

class Alarm;

class AlarmDeregistrationCommand : public SceneRegistrationCommand
{
public:

	AlarmDeregistrationCommand() = delete;
	AlarmDeregistrationCommand(Alarm* al);
	AlarmDeregistrationCommand(const AlarmDeregistrationCommand&) = delete;
	AlarmDeregistrationCommand& operator = (const AlarmDeregistrationCommand&) = delete;
	~AlarmDeregistrationCommand() = default;

	void Execute() override;

private:

	Alarm* p_al;

};

#endif
