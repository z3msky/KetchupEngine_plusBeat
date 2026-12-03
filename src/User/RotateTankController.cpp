#include <AzulCore.h>
#include "RotateTankController.h"
#include "TankMovementInput.h"
#include "Tank.h"
#include "KeyEvent.h"

RotateTankController::RotateTankController()
	: TankController(TeamID::FRIEND), m_triggerPulled(false)
{
}

RotateTankController::~RotateTankController()
{
}

void RotateTankController::OnAttach()
{
	TankMovementInput in;
	in.TurnLeft = true;
	p_tank->SetInputStruct(in);
}

bool RotateTankController::IsTriggerPulled()
{
	return m_triggerPulled;
}

Transform& RotateTankController::GetTarget()
{
	return m_target;
}
