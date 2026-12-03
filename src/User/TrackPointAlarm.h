#ifndef SwitchSceneAlarm_COMMAND_H
#define SwitchSceneAlarm_COMMAND_H

#include "Alarm.h"

class TrackDefiner;

class TrackPointAlarm : public Alarm
{
public:
	TrackPointAlarm(TrackDefiner* def): p_def(def) {};
	TrackPointAlarm(const TrackPointAlarm&) = delete;
	TrackPointAlarm& operator = (const TrackPointAlarm&) = delete;
	~TrackPointAlarm() {};

	void AlarmBehavior() override;

private:

	TrackDefiner* p_def;

};

#endif 
