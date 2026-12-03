#include "FireRocketBehavior.h"
#include "Rocket.h"
#include "TimeManager.h"
#include "Visualizer.h"

void FireRocketBehavior::Update(Rocket* rocket)
{
	Visualizer::ShowPoint(rocket->m_targetPos, 0.1f, Vect(0, 0, 1));
	Visualizer::ShowPipe(rocket->GetTransform().GetPos(), rocket->m_targetPos, 0.01f, Vect(0, 0, 1));

	if (rocket->GetTransform().GetPos().Y() <= -10)
	{
		rocket->SubmitSceneExit();
		return;
	}

	float deltaTime = TimeManager::GetFrameTime();

	rocket->m_velocity += rocket->m_accel * deltaTime;
	if (rocket->m_velocity >= rocket->m_topSpeed) rocket->m_velocity = rocket->m_topSpeed;

	Matrix mov(TRANS, Vect(0, 0, rocket->m_velocity * deltaTime));
	Matrix rotTrans = mov * rocket->GetTransform().GetRotTrans();

	rocket->m_transform.SetRotTrans(rotTrans);

}

RocketBehavior* FireRocketBehavior::NextBehavior(Rocket* rocket)
{
	rocket;
	return this;
}