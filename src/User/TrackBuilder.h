#ifndef TrackBuilder_H
#define TrackBuilder_H

#include "Track.h"

class TrackBuilder
{
public:

	static void BuildTrack(Track* track, Track::TrackID id);

private:

	static void Simulator1(Track* track);

};

#endif