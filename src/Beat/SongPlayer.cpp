#include "SongPlayer.h"

#include "TimeManager.h"
#include "SoundManager.h"
#include "FontManager.h"
#include "SpriteString.h"
#include "SongFinishedBehavior.h"

SongPlayer::SongPlayer()
	: p_song(nullptr), m_len(0), m_apparentTime(0), m_lastSongTime(0), m_timeSinceLastChange(0),
	  p_finish(new SongFinishedBehavior())

{
	p_timer = new SpriteString("0/0", FontManager::Get("Myanmar30"));
	p_timer->SetPos(100, 620);
}

SongPlayer::SongPlayer(SongFinishedBehavior* songFinishBehavior)
	: p_song(nullptr), m_len(0), m_apparentTime(0), m_lastSongTime(0), m_timeSinceLastChange(0),
	  p_finish(songFinishBehavior)
{
	p_timer = new SpriteString("0/0", FontManager::Get("Myanmar30"));
	p_timer->SetPos(100, 620);
}

SongPlayer::~SongPlayer()
{
	if (p_song) p_song->stop();

	delete p_timer;
	delete p_finish;
}

void SongPlayer::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
}

void SongPlayer::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
}

void SongPlayer::Update()
{
	if (!p_song) return;

	float fps = 1/TimeManager::GetFrameTime();

	p_timer->SetText(std::to_string(GetTime()) + "   fps: " + std::to_string(fps));
}

void SongPlayer::Draw2D()
{
	p_timer->Render();
}

void SongPlayer::LoadSong(std::string path)
{
	p_song = SoundManager::Load(path);
	m_len = p_song->getPlayLength();
	p_song->setVolume(100.0f);
	m_songDone = false;
}

void SongPlayer::Play()
{
	if (!p_song) return;
	p_song->setIsPaused(false);
	p_song->setIsLooped(false);

	m_paused = false;
}

void SongPlayer::Pause()
{
	if (!p_song) return;
	p_song->setIsPaused(true);

	m_paused = true;
}

void SongPlayer::SetSongFinishedBehavior(SongFinishedBehavior* songFinishBehavior)
{
	if (p_finish) delete p_finish;
	p_finish = songFinishBehavior;
}

void SongPlayer::UpdateTime()
{
	if (!m_songDone)
	{
		float msTime = (float)p_song->getPlayPosition();
		float sTime = msTime / 1000.0f;
		float dT = (!m_paused)* TimeManager::GetFrameTime();

		if (sTime == m_lastSongTime)
		{
			m_timeSinceLastChange += dT;
			m_apparentTime = m_lastSongTime + m_timeSinceLastChange;
		}
		else
		{
			m_lastSongTime = sTime;
			m_timeSinceLastChange = 0;
			m_apparentTime = m_lastSongTime;
		}

		if (p_song->isFinished())
		{
			p_finish->Execute();
			m_songDone = true;
		}
	}
}

float SongPlayer::GetTime()
{
	return m_apparentTime;
}