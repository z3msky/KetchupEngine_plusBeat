#ifndef SwitchSceneAlarm_COMMAND_H
#define SwitchSceneAlarm_COMMAND_H

#include "Alarm.h"

class Frigate;

class DemoAlarm : public Alarm
{
public:
	DemoAlarm() {};
	DemoAlarm(const DemoAlarm&) = delete;
	DemoAlarm& operator = (const DemoAlarm&) = delete;
	~DemoAlarm() {};

	void AlarmBehavior() override;
};

#endif 
