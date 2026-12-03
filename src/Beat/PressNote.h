#ifndef PressNote_H
#define PressNote_H

#include "Note.h"

class PressNote : public Note
{
public:

	PressNote() = delete;
	PressNote(float time, MusicScoreManager* scoreMan, Lane* lane);
	PressNote(const PressNote&) = default;
	PressNote& operator = (const PressNote&) = default;
	~PressNote();

	void Press(float currTime) override;

private:

};

#endif