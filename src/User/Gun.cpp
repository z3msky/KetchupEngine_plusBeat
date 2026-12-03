#include "Gun.h"
#include "FireGunCooldown.h"
#include "TankController.h"
#include "ScreenShaker.h"

Gun::Gun(Entity* bulletSource)
	: m_team(TeamID::NEUTRAL), m_fireState(FireState::IDLE), p_cooldown(new FireGunCooldown(this)), p_bulletSource(bulletSource), p_target(nullptr), p_controller(nullptr)
{

	if (m_spec.firemode == FireMode::BOTH)
	{
		// for later functionality of firemode switching
		m_fireMode = FireMode::AUTO;
	}
	else
	{
		m_fireMode = m_spec.firemode;
	}
}

Gun::~Gun()
{
	delete p_cooldown;
}

void Gun::AttachController(TankController* con)
{
	p_controller = con;
}

void Gun::SetTarget(Entity* target)
{
	p_target = target;
}

void Gun::SetTeam(TeamID team)
{
	m_team = team;
}

void Gun::Trigger()
{
	assert(p_controller && "must be triggered by p_controller");
	if (m_fireState == FireState::IDLE)
	{
		FireBullet(&p_bulletSource->GetTransform(), &p_controller->GetTarget());
		m_fireState = FireState::COOLDOWN;
		p_cooldown->SubmitRegistration(m_spec.cooldown);
	}
}

void Gun::CooldownEnd()
{
	m_fireState = FireState::IDLE;
	assert(p_controller && "No controller at cooldown end");
	if ( m_fireMode == FireMode::AUTO && p_controller->IsTriggerPulled()) Trigger();
}