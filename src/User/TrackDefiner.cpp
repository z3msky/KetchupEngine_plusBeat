#include "TrackDefiner.h"

#include "TimeManager.h"
#include "Tank.h"
#include "Track.h"
#include "TrackPointAlarm.h"

TrackDefiner::TrackDefiner(Tank* tank, Track* track)
	: p_tank(tank), p_track(track)
{
	p_alarm = new TrackPointAlarm(this);
}

TrackDefiner::~TrackDefiner()
{
	delete p_alarm;

	for (auto i = str.begin(); i != str.end(); i++)
	{
		Trace::out(i->c_str());
	}
}

void TrackDefiner::MakePoint()
{
	Vect p = p_tank->GetTransform().GetPos();
	str.push_back("track->push_back(Vect(" + std::to_string(p.X()) + "f, " + std::to_string(p.Y()) + "f, " + std::to_string(p.Z()) + "f));\n");
	p_track->push_back(p);
	p_track->GenerateMesh();
}

void TrackDefiner::EnterScene()
{
	p_alarm->SubmitRegistrationTime(0.33333f, 60);
}

void TrackDefiner::ExitScene()
{
	if (p_alarm->isRegisteredOrPending()) p_alarm->SubmitDeregistration();
}