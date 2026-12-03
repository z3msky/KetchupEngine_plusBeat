#include "Lane.h"

#include "PressNote.h"
#include "ReleaseNote.h"
#include "MusicConstant.h"
#include "SpriteString.h"
#include "SongPlayer.h"
#include "SoundManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "FontManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"

Lane::Lane(SongPlayer* songPlayer, MusicScoreManager* scoreManager, AZUL_KEY key, Matrix rotTrans, float textX)
	: p_songPlayer(songPlayer), p_scoreManager(scoreManager), m_key(key)
{
	//create graphics objects
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_lane = new GraphicsObject_TextureLight(
		ModelManager::Get("lane"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("lane"),
		LightColor,
		LightPos);

	pGObj_judge = new GraphicsObject_TextureLight(
		ModelManager::Get("judge"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("judge"),
		LightColor,
		LightPos);

	m_transform.SetRotTrans(rotTrans);

	Matrix world = m_transform.GetWorld();
	pGObj_lane->SetWorld(world);

	m_judgeOffset = Matrix(IDENTITY);
	world *= m_judgeOffset;
	pGObj_judge->SetWorld(world);

	p_infoText = new SpriteString("___", FontManager::Get("Myanmar30"));
	p_infoText->SetPos(textX, 100);

	m_firstInvis = m_upcomingNotes.begin();
}

Lane::~Lane()
{
	delete pGObj_lane;
	delete pGObj_judge;
	delete p_infoText;

	for each (Note * n in m_upcomingNotes)
	{
		delete n;
	}

	for each (Note * n in m_finishedNotes)
	{
		delete n;
	}
}

void Lane::ClearNotes()
{
	for each (Note * n in m_upcomingNotes)
	{
		delete n;
	}
	m_upcomingNotes.clear();
	//Trace::out("Cleared. ");
	PrintCount();
}

void Lane::AddPressNote(float time)
{
	Note* myNote = new PressNote(time, p_scoreManager, this);
	NoteRef ref = m_upcomingNotes.insert(m_upcomingNotes.end(), myNote);
	myNote->SetSelfRef(ref);

	m_firstInvis = m_upcomingNotes.begin();
}

void Lane::AddHoldNote(float start, float end)
{
	PressNote* press = new PressNote(start, p_scoreManager, this);
	ReleaseNote* release = new ReleaseNote(end, p_scoreManager, this);

	NoteRef pRef = m_upcomingNotes.insert(m_upcomingNotes.end(), press);
	NoteRef rRef = m_upcomingNotes.insert(m_upcomingNotes.end(), release);

	press->SetSelfRef(pRef);
	release->SetSelfRef(rRef);
	release->ConnectToPressNote(press);

	m_firstInvis = m_upcomingNotes.begin();
}

void Lane::TriggerPressNote()
{
	float currTime = p_songPlayer->GetTime();
	Note* note = CuedNote();

	if (note)
	{
		float timeToCued = note->GetTargetTime() - currTime;

		// First, check if note is within hit range (Bad timing window)
		if (timeToCued <= MusicConfig.bad)
		{
			note->Press(currTime);
		}
	}
}

void Lane::TriggerReleaseNote()
{
	float currTime = p_songPlayer->GetTime();
	Note* note = CuedNote();

	if (note)
	{
		note->Release(currTime);
	}
}

void Lane::PrintCount()
{
	//Trace::out("%d Notes in lane\n", (int)m_upcomingNotes.size());
}

void Lane::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
	Inputable::SubmitRegistration(m_key, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(m_key, KeyEvent::KEY_RELEASED);
}

void Lane::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
	Inputable::SubmitDeregistration(m_key, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(m_key, KeyEvent::KEY_RELEASED);
}

void Lane::KeyPressed(AZUL_KEY k)
{
	TriggerPressNote();
	k;
}

void Lane::KeyReleased(AZUL_KEY k)
{
	TriggerReleaseNote();
	k;
}

void Lane::Update()
{
	float currTime = p_songPlayer->GetTime();

	// Add notes to scene
	while (m_firstInvis != m_upcomingNotes.end())
	{
		Note* currNote = *m_firstInvis;
		float timeToNote = currNote->GetTargetTime() - currTime;
		if (timeToNote <= MusicConfig.foresight)
		{
			currNote->SubmitSceneEntry();
			m_firstInvis++;
		}
		else
		{
			break;
		}
	}

	// Note Timeout
	Note* cued = CuedNote();
	if (cued)
	{
		float timeToCued = cued->GetTargetTime() - currTime;
		if (timeToCued < -MusicConfig.bad)
		{
			cued->Press(currTime);
			cued->Release(currTime);
		}
	}

	// Move notes
	for (NoteRef r = m_upcomingNotes.begin(); r != m_upcomingNotes.end() && r != m_firstInvis; r++)
	{
		Note* n = *r;
		n->UpdatePos(m_transform.GetPos().X(), currTime);
	}
	
}

Note* Lane::CuedNote()
{
	if (m_upcomingNotes.size() == 0) return nullptr;
	return *m_upcomingNotes.begin();
}

void Lane::PopNote()
{
	Note* note = m_upcomingNotes.front();
	m_upcomingNotes.pop_front();
	m_finishedNotes.push_back(note);
}

void Lane::RemoveNote(NoteRef note)
{
	m_finishedNotes.push_back(*note);
	m_upcomingNotes.erase(note);
}

void Lane::Draw()
{
	pGObj_lane->Render(SceneManager::GetCurrentScene()->GetMainCam());
	pGObj_judge->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Lane::Draw2D()
{
	p_infoText->Render();
}

