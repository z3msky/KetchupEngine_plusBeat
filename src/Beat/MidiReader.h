#ifndef MidiReader_H
#define MidiReader_H

#include <MidiFile.h>
#include <string>
#include <vector>

class Lane;

class MidiReader
{
public:

	MidiReader();
	MidiReader(const MidiReader&) = delete;
	MidiReader& operator = (const MidiReader&) = delete;
	~MidiReader();

	void AddLane(Lane* lane);
	void SetupLanes(std::string path);

private:

	std::vector<Lane*> m_lanes;

};

#endif