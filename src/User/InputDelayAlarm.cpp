#include "InputDelayAlarm.h"

#include "SongLibrary.h"

InputDelayAlarm::InputDelayAlarm(SongLibrary* lib)
	: p_lib(lib)
{

}

void InputDelayAlarm::AlarmBehavior()
{
	p_lib->SubmitForInput();
}