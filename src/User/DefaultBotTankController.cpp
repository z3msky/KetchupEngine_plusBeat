#include <AzulCore.h>
#include "DefaultBotTankController.h"
#include "BotUpdateTick.h"
#include "Tank.h"
#include "KeyEvent.h"
#include "TimeManager.h"
#include "StageScene.h"

DefaultBotTankController::DefaultBotTankController(Entity* target, StageScene* scene)
	: p_target(target), m_triggerPulled(false), p_scene(scene)
{
	m_input.TurnLeft = true;
}

DefaultBotTankController::~DefaultBotTankController()
{
}

bool DefaultBotTankController::IsTriggerPulled()
{
	return m_triggerPulled;
}

Transform& DefaultBotTankController::GetTarget()
{
	return p_target->GetTransform();
}

void DefaultBotTankController::UpdateInput()
{
	srand((int)(10000.0f * TimeManager::GetFrameTime()));

	Vect targetToMe = p_tank->GetTransform().GetPos() - p_target->GetTransform().GetPos();
	float dist = targetToMe.mag();

	if (dist <= m_fireRange && (rand() % 4 == 0))
	{
		PrimaryFire();
		m_triggerPulled = true;
	}
	else
	{
		m_triggerPulled = false;
	}

	if (rand() % 5 == 0)
	{
		m_input.TurnLeft = !m_input.TurnLeft;
		m_input.TurnRight = !m_input.TurnRight;
	}

	m_input.GoForward = true;

	assert(p_tank);
	p_tank->SetInputStruct(m_input);

}

void DefaultBotTankController::OnDeath()
{
	p_scene->AddKill();
}
