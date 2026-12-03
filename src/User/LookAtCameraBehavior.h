#ifndef LookAtCameraBehavior_H
#define LookAtCameraBehavior_H

#include "CameraBehavior.h"

class Entity;

class LookAtCameraBehavior : public CameraBehavior
{
public:

	LookAtCameraBehavior() = delete;
	LookAtCameraBehavior(CameraController* con, Entity* target, Vect pos);
	LookAtCameraBehavior(const LookAtCameraBehavior&) = delete;
	LookAtCameraBehavior& operator = (const LookAtCameraBehavior&) = delete;
	virtual ~LookAtCameraBehavior() {};

	void UpdatePosLookat() override;

private:

	Vect m_pos;
	Entity* p_target;

};

#endif
