#ifndef SongFinishedBehavior_H
#define SongFinishedBehavior_H

#include "Command.h"

class SongFinishedBehavior : public Command
{
public:

	SongFinishedBehavior() = default;
	SongFinishedBehavior(const SongFinishedBehavior&) = delete;
	SongFinishedBehavior& operator = (const SongFinishedBehavior&) = delete;
	virtual ~SongFinishedBehavior() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	This method is called by the SongPlayer when the song finishes. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Execute() override { Trace::out("Default song finish behavior\n"); };

};

#endif
