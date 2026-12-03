#ifndef Rocket_H
#define Rocket_H

#include "Entity.h"

class RocketFactory;
class RocketBehavior;
class Tank;

class Rocket : public Entity
{
public:

	const float m_climbHeight = 1;
	const float m_climbDamp = 1;
	const float m_climbSpeed = 5;

	const float m_rotSpeed = 10;
	const float m_rotAccel = 5;

	const float m_topSpeed = 30;
	const float m_accel = 5;

	Rocket();
	Rocket(const Rocket&) = delete;
	Rocket& operator = (const Rocket&) = delete;
	~Rocket();

	void SetTarget(Vect targPos);
	void SetBehavior(RocketBehavior* b);

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw() override;

	void Collide(Tank* tank);

private:

	friend class ClimbRocketBehavior;
	friend class AimRocketBehavior;
	friend class FireRocketBehavior;

	float m_velocity;

	GraphicsObject_TextureLight* pGObj_RocketLight;
	Vect m_targetPos;

	RocketBehavior* p_currBehavior;
};

#endif