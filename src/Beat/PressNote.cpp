#include "PressNote.h"

#include "MusicConstant.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "SoundManager.h"
#include "MusicScoreManager.h"
#include "LaneAttorney.h"

PressNote::PressNote(float time, MusicScoreManager* scoreMan, Lane* lane)
	: Note(time, scoreMan, lane)
{
	//create graphics objects
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_note = new GraphicsObject_TextureLight(
		ModelManager::Get("note"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("pressnote"),
		LightColor,
		LightPos);

	Matrix world = m_transform.GetWorld();
	pGObj_note->SetWorld(world);
}

PressNote::~PressNote()
{

}

void PressNote::Press(float currTime)
{
	float timeToNote = m_time - currTime;
	if (timeToNote >= -MusicConfig.bad) SoundManager::Play("Sounds/hit.wav");
	//else SoundManager::Play("Sounds/badnote.wav");

	p_scoreManager->ScoreNote(timeToNote);
	LaneAttorney::Notes::Remove(p_lane, m_ref);
	SubmitSceneExit();
}