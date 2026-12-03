#include <AzulCore.h>
#include "BotTankControllerBase.h"
#include "BotUpdateTick.h"
#include "TankMovementInput.h"
#include "Tank.h"
#include "KeyEvent.h"

BotTankControllerBase::BotTankControllerBase()
	: TankController(TeamID::ENEMY), p_tickAlarm(new BotUpdateTick(this, m_reactionTime))
{
}

BotTankControllerBase::~BotTankControllerBase()
{
	delete p_tickAlarm;
}

void BotTankControllerBase::EnterScene()
{
	p_tickAlarm->SubmitRegistration(m_reactionTime);
}

void BotTankControllerBase::ExitScene()
{
	if (p_tickAlarm->isRegisteredOrPending()) p_tickAlarm->SubmitDeregistration();
}
