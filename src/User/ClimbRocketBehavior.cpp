#include "ClimbRocketBehavior.h"
#include "Rocket.h"
#include "TimeManager.h"
#include "Visualizer.h"

AimRocketBehavior ClimbRocketBehavior::m_aim;

void ClimbRocketBehavior::Update(Rocket* rocket)
{
	Visualizer::ShowPoint(rocket->m_targetPos, 0.1f, Vect(1, 0, 0));
	Visualizer::ShowPipe(rocket->GetTransform().GetPos(), rocket->m_targetPos, 0.01f, Vect(1, 0, 0));

	float deltaTime = TimeManager::GetFrameTime();

	rocket->m_velocity += rocket->m_climbDamp * deltaTime;
	float movAmt = deltaTime * rocket->m_velocity;
	Matrix mov = Matrix(TRANS, Vect(0, 0, movAmt));
	Matrix rotTrans = rocket->GetTransform().GetRotTrans();
	rotTrans = mov * rotTrans;


	rocket->GetTransform().SetRotTrans(rotTrans);
}

RocketBehavior* ClimbRocketBehavior::NextBehavior(Rocket* rocket)
{
	if (rocket->GetTransform().GetPos().Y() >= rocket->m_climbHeight) return &m_aim;
	else return this;
}