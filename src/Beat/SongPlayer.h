#ifndef SongPlayer_H
#define SongPlayer_H

#include <irrKlang.h>
#include <string>
#include "GameObject.h"

class SpriteString;
class SongFinishedBehavior;

class SongPlayer : public GameObject
{
public:

	SongPlayer();
	SongPlayer(SongFinishedBehavior* songFinishBehavior);
	SongPlayer(const SongPlayer&) = delete;
	SongPlayer& operator = (const SongPlayer&) = delete;
	~SongPlayer();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw2D() override;

	void SetSongFinishedBehavior(SongFinishedBehavior* songFinishBehavior);
	void LoadSong(std::string path);

	void Play();
	void Pause();

	void UpdateTime();
	float GetTime();

private:

	bool m_paused;


	irrklang::ISound* p_song;
	SpriteString* p_timer;
	unsigned int m_len;

	float m_apparentTime;
	float m_lastSongTime;
	float m_timeSinceLastChange;

	bool m_songDone;
	SongFinishedBehavior* p_finish;

};

#endif
