#ifndef Lane_H
#define Lane_H

#include <list>

#include "Entity.h"

class Note;
class SongPlayer;
class SpriteString;
class MusicScoreManager;

class Lane : public Entity
{
public:

	using NoteList = std::list<Note*>;
	using NoteRef = NoteList::iterator;

	Lane() = delete;
	Lane(SongPlayer* songPlayer, MusicScoreManager* scoreManager, AZUL_KEY key, Matrix rotTrans, float textX);
	Lane(const Lane&) = delete;
	Lane& operator = (const Lane&) = delete;
	~Lane();

	void ClearNotes();
	void AddPressNote(float time);
	void AddHoldNote(float start, float end);
	void PrintCount();

	void EnterScene() override;
	void ExitScene() override;
	void Update() override;
	void Draw() override;
	void Draw2D() override;
	void KeyPressed(AZUL_KEY k) override;
	void KeyReleased(AZUL_KEY k) override;

private:

	GraphicsObject_TextureLight* pGObj_lane;
	GraphicsObject_TextureLight* pGObj_judge;

	AZUL_KEY m_key;
	SongPlayer* p_songPlayer;
	MusicScoreManager* p_scoreManager;
	SpriteString* p_infoText;

	NoteList m_upcomingNotes;
	NoteList m_finishedNotes;
	NoteRef m_firstInvis;

	Matrix m_judgeOffset;

	void TriggerPressNote();
	void TriggerReleaseNote();

	Note* CuedNote();
	void PopNote();

	friend class LaneAttorney;
	void RemoveNote(NoteRef note);
};

#endif