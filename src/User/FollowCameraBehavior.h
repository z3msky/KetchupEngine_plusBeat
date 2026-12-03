#ifndef FollowCameraBehavior_H
#define FollowCameraBehavior_H

#include "CameraBehavior.h"

class Entity;

class FollowCameraBehavior : public CameraBehavior
{
public:

	FollowCameraBehavior() = delete;
	FollowCameraBehavior(CameraController* con, Entity* target, Vect offset);
	FollowCameraBehavior(const FollowCameraBehavior&) = delete;
	FollowCameraBehavior& operator = (const FollowCameraBehavior&) = delete;
	virtual ~FollowCameraBehavior() {};

	void UpdatePosLookat() override;

private:

	Entity* p_target;
	Vect m_offset;

};

#endif
