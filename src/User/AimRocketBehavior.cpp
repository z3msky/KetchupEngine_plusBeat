#include "AimRocketBehavior.h"
#include "Rocket.h"
#include "TimeManager.h"
#include "VectApp.h"
#include "Visualizer.h"

FireRocketBehavior AimRocketBehavior::m_fire;

void AimRocketBehavior::Update(Rocket* rocket)
{
	Visualizer::ShowPoint(rocket->m_targetPos, 0.1f, Vect(0, 1, 0));
	Visualizer::ShowPipe(rocket->GetTransform().GetPos(), rocket->m_targetPos, 0.01f, Vect(0, 1, 0));

	float deltaTime = TimeManager::GetFrameTime();
	float rotAmt = rocket->m_rotSpeed * deltaTime;

	Matrix rot(RotAxisAngleType::ROT_AXIS_ANGLE, Vect(1, 0, 0), rotAmt);
	Matrix rotTrans = rot * rocket->GetTransform().GetRotTrans();

	rocket->GetTransform().SetRotTrans(rotTrans);
}

RocketBehavior* AimRocketBehavior::NextBehavior(Rocket* rocket)
{
	Vect meToTarg = rocket->m_targetPos - rocket->GetTransform().GetPos();
	meToTarg.norm();
	Vect aim = rocket->GetTransform().GetFwdVect();

	Vect error = meToTarg - aim;

	if (error.Y() >= 0)
	{
		return &m_fire;
	}
	else
	{
		return this;
	}
}