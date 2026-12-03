#include "MidiReader.h"

#include "Note.h"
#include "Lane.h"
#include "MusicConstant.h"

MidiReader::MidiReader()
{
	
}

MidiReader::~MidiReader()
{

}

void MidiReader::AddLane(Lane* lane)
{
	m_lanes.push_back(lane);
}

void MidiReader::SetupLanes(std::string path)
{
	smf::MidiFile midi;
	midi.read(path);
	assert(midi.status());
	midi.doTimeAnalysis();

	//int trackCount = midi.getTrackCount();
	//Trace::out("TrackCount: %d\n", trackCount);
	midi.joinTracks();
	midi.sortTrack(0);

	int count;
	float start = -1;
	float end = -1;
	int noteNumber = 60;
	for each (Lane* lane in m_lanes)
	{
		lane->ClearNotes();
		count = 0;
		for (int note = 0; note < midi[0].size(); note++)
		{
			if (midi[0][note].getKeyNumber() == noteNumber)
			{
				if (midi[0][note].isNoteOn()) {
					// Note start
					start = (float)midi[0][note].seconds;
					end = -1;
				}

				if (midi[0][note].isNoteOff()) {
					// Note end
					assert(end == -1);
					end = (float)midi[0][note].seconds;
					
					float duration = end - start;
					if (duration < MusicConfig.holdNoteThreshold)
					{
						// Simple press note
						lane->AddPressNote(start);
						count++;
					}
					else
					{
						// Hold note
						lane->AddHoldNote(start, end);
						count += 2;
					}

					
					
				}
			}
		}
		//Trace::out("Lane %d read Count: %d\n", lane, count);
		lane->PrintCount();
		noteNumber--;
	}
}