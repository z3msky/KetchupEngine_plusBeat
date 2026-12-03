#ifndef ReleaseNote_H
#define ReleaseNote_H

#include <irrKlang.h>

#include "Entity.h"
#include "Lane.h"

#include "PressNote.h"

class ReleaseNote : public Note
{
public:

	ReleaseNote() = delete;
	ReleaseNote(float time, MusicScoreManager* scoreMan, Lane* lane);
	ReleaseNote(const ReleaseNote&) = default;
	ReleaseNote& operator = (const ReleaseNote&) = default;
	~ReleaseNote();

	void ConnectToPressNote(PressNote* press);

	void ReadyNote() override;
	void Release(float currTime) override;

	void UpdatePos(float xPos, float currTime) override;
	void Draw() override;

private:

	GraphicsObject_TextureLight* pGObj_connector;

	PressNote* p_press;
	float m_pressRelZ;


};

#endif