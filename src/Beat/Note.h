#ifndef Note_H
#define Note_H

#include "Entity.h"
#include "Lane.h"

class MusicScoreManager;

class Note : public Entity
{
public:

	Note() = delete;
	Note(float time, MusicScoreManager* scoreMan, Lane* lane);
	Note(const Note&) = default;
	Note& operator = (const Note&) = default;
	virtual ~Note();

	void SetSelfRef(Lane::NoteRef myRef);
	float GetTargetTime();

	virtual void ReadyNote() {};
	virtual void UpdatePos(float xPos, float currTime);
	virtual void Press(float currTime);
	virtual void Release(float currTime);

	void EnterScene() override;
	void ExitScene() override;
	virtual void Draw() override;

protected:

	float m_time;
	Lane::NoteRef m_ref;

	GraphicsObject_TextureLight* pGObj_note;

	Lane* p_lane;
	MusicScoreManager* p_scoreManager;
};

#endif