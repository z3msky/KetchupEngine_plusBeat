#include "Note.h"

#include "MusicScoreManager.h"
#include "MusicConstant.h"
#include "SoundManager.h"
#include "LaneAttorney.h"

Note::Note(float time, MusicScoreManager* scoreMan, Lane* lane)
	: m_time(time), p_scoreManager(scoreMan), p_lane(lane)
{
}

void Note::SetSelfRef(Lane::NoteRef myRef)
{
	m_ref = myRef;
}

Note::~Note()
{
	delete pGObj_note;
}

void Note::UpdatePos(float xPos, float currTime)
{
	float timeToNote = m_time - currTime;
	float zPos = timeToNote * MusicConfig.noteSpeed;

	Matrix world(TRANS, Vect(xPos, 0, zPos));
	pGObj_note->SetWorld(world);
}

void Note::Press(float currTime)
{
	currTime;
}

void Note::Release(float currTime)
{
	currTime;
}

float Note::GetTargetTime()
{
	return m_time;
}

void Note::EnterScene()
{
	Drawable::SubmitRegistration();
}

void Note::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void Note::Draw()
{
	pGObj_note->Render(SceneManager::GetCurrentScene()->GetMainCam());
}
