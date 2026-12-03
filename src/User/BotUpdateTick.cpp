#include "BotUpdateTick.h"
#include "BotTankControllerBase.h"

BotUpdateTick::BotUpdateTick(BotTankControllerBase* con, float tickTime)
	: p_botController(con), m_tickTime(tickTime)
{
	assert(con);
}

void BotUpdateTick::AlarmBehavior()
{
	p_botController->UpdateInput();
	this->SubmitRegistration(m_tickTime);
}