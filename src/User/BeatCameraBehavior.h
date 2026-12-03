#ifndef BeatCameraBehavior_H
#define BeatCameraBehavior_H

#include "CameraBehavior.h"

class Entity;

class BeatCameraBehavior : public CameraBehavior
{
public:

	BeatCameraBehavior() = delete;
	BeatCameraBehavior(CameraController* con, Vect camPos, Vect judgePos);
	BeatCameraBehavior(const BeatCameraBehavior&) = delete;
	BeatCameraBehavior& operator = (const BeatCameraBehavior&) = delete;
	virtual ~BeatCameraBehavior() {};

	void UpdatePosLookat() override;

private:

	Vect m_camPos;
	Vect m_judgementPos;

};

#endif
