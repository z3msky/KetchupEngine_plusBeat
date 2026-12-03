#include "GameSongFinishedBehavior.h"
#include "MusicScoreManager.h"

GameSongFinishedBehavior::GameSongFinishedBehavior(MusicScoreManager* scoreMan)
	:p_scoreMan(scoreMan)
{

}

void GameSongFinishedBehavior::Execute()
{
	p_scoreMan->GoToReport();
}