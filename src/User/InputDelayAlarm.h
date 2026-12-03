#ifndef InputDelayAlarm_COMMAND_H
#define InputDelayAlarm_COMMAND_H

#include "Alarm.h"

class SongLibrary;

class InputDelayAlarm : public Alarm
{
public:

	InputDelayAlarm(SongLibrary* lib);
	InputDelayAlarm(const InputDelayAlarm&) = delete;
	InputDelayAlarm& operator = (const InputDelayAlarm&) = delete;
	~InputDelayAlarm() {};

	void AlarmBehavior() override;

private:

	SongLibrary* p_lib;

};

#endif 
