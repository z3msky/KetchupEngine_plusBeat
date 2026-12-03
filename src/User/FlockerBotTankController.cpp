#include <AzulCore.h>
#include "FlockerBotTankController.h"
#include "BotUpdateTick.h"
#include "TankMovementInput.h"
#include "Tank.h"
#include "KeyEvent.h"

FlockerBotTankController::FlockerBotTankController(Entity* target)
	: p_target(target)
{
}

FlockerBotTankController& FlockerBotTankController::operator = (const FlockerBotTankController& other)
{
	p_tank = other.p_tank;
	p_target = other.p_target;

	return *this;
}

FlockerBotTankController::~FlockerBotTankController()
{
}

bool FlockerBotTankController::IsTriggerPulled()
{
	return true;
}

//Transform& FlockerBotTankController::GetTarget()
//{
//	return p_target->GetTransform();
//}

void FlockerBotTankController::UpdateInput()
{
}