#ifndef TrackDefiner_H
#define TrackDefiner_H

#include <list>
#include <string>
#include <GameObject.h>

class Tank;
class Track;
class TrackPointAlarm;

class TrackDefiner : public GameObject
{
public:

	TrackDefiner(Tank* tank, Track* track);
	TrackDefiner(const TrackDefiner&) = delete;
	TrackDefiner& operator = (const TrackDefiner&) = delete;
	~TrackDefiner();

	void MakePoint();

private:

	void EnterScene() override;
	void ExitScene() override;

	Tank* p_tank;
	Track* p_track;
	TrackPointAlarm* p_alarm;

	std::list<std::string> str;

};

#endif