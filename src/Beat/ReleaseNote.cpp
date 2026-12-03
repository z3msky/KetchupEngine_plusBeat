#include "ReleaseNote.h"

#include "MusicConstant.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "SoundManager.h"
#include "MusicScoreManager.h"
#include "LaneAttorney.h"
#include "Visualizer.h"
#include "Colors.h"

ReleaseNote::ReleaseNote(float time, MusicScoreManager* scoreMan, Lane* lane)
	: Note(time, scoreMan, lane)
{
	//create graphics objects
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_note = new GraphicsObject_TextureLight(
		ModelManager::Get("note"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("relnote"),
		LightColor,
		LightPos);

	//create graphics objects
	pGObj_connector = new GraphicsObject_TextureLight(
		ModelManager::Get("connector"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("connector"),
		LightColor,
		LightPos);

	Matrix world = m_transform.GetWorld();
	pGObj_note->SetWorld(world);
}

ReleaseNote::~ReleaseNote()
{
	delete pGObj_connector;
}

void ReleaseNote::ConnectToPressNote(PressNote* press)
{
	p_press = press;

	float pressTime = press->GetTargetTime();
	float timeDiff = GetTargetTime() - pressTime;
	
	m_pressRelZ = timeDiff * MusicConfig.noteSpeed;
}

void ReleaseNote::ReadyNote()
{
}

void ReleaseNote::Release(float currTime)
{
	float timeToNote = m_time - currTime;
	if (timeToNote >= -MusicConfig.bad) SoundManager::Play("Sounds/hit.wav");
	//else SoundManager::Play("Sounds/badnote.wav");

	p_scoreManager->ScoreNote(timeToNote);
	LaneAttorney::Notes::Remove(p_lane, m_ref);
	SubmitSceneExit();
}

void ReleaseNote::UpdatePos(float xPos, float currTime)
{
	float timeToNote = m_time - currTime;
	float zPos = timeToNote * MusicConfig.noteSpeed;

	Matrix world(TRANS, Vect(xPos, 0, zPos));
	pGObj_note->SetWorld(world);

	Matrix cWorld = Matrix(SCALE, 1, 1, m_pressRelZ) * world * Matrix(TRANS, Vect(0, 0, 0.5f));
	pGObj_connector->SetWorld(cWorld);
}

void ReleaseNote::Draw()
{
	pGObj_note->Render(SceneManager::GetCurrentScene()->GetMainCam());
	pGObj_connector->Render(SceneManager::GetCurrentScene()->GetMainCam());
}