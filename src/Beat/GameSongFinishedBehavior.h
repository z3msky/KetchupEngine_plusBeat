#ifndef GameSongFinishedBehavior_H
#define GameSongFinishedBehavior_H

#include "SongFinishedBehavior.h"

class MusicScoreManager;

class GameSongFinishedBehavior : public SongFinishedBehavior
{
public:

	GameSongFinishedBehavior() = delete;
	GameSongFinishedBehavior(MusicScoreManager* scoreMan);
	GameSongFinishedBehavior(const GameSongFinishedBehavior&) = delete;
	GameSongFinishedBehavior& operator = (const GameSongFinishedBehavior&) = delete;
	~GameSongFinishedBehavior() {};

	virtual void Execute() override;

private:

	MusicScoreManager* p_scoreMan;

};

#endif
