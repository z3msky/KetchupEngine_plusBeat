#include "TrackPointAlarm.h"

#include "TrackDefiner.h"
#include "TimeManager.h"

void TrackPointAlarm::AlarmBehavior()
{
	p_def->MakePoint();
}