#ifndef LaneAttorney_H
#define LaneAttorney_H

#include "Lane.h"

class LaneAttorney
{
public:

	class Notes
	{
		friend class Note;
		friend class PressNote;
		friend class ReleaseNote;
		static void Remove(Lane* lane, Lane::NoteRef note) { lane->RemoveNote(note); };
	};
};

#endif
