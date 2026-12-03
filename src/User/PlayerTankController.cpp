#include <AzulCore.h>
#include "PlayerTankController.h"
#include "TankMovementInput.h"
#include "Tank.h"
#include "KeyEvent.h"
#include "AimReticle.h"
#include "HUD.h"
#include "ScreenShaker.h"
#include "StageScene.h"

PlayerTankController::PlayerTankController(StageScene* scene)
	: TankController(TeamID::FRIEND), p_scene(scene)
{
	p_reticle = new AimReticle();
}

PlayerTankController::~PlayerTankController()
{
	delete p_reticle;
}

void PlayerTankController::SetTank(Tank* t)
{
	p_tank = t;
	p_reticle->SetTank(t);

	int health;
	int max;
	p_tank->GetHealth(health, max);

	HUD::UpdateHealthBar(health, max);
}

Transform& PlayerTankController::GetTarget()
{
	return p_reticle->GetTransform();
}

bool PlayerTankController::IsTriggerPulled()
{
	return Mouse::GetKeyState(primary_fire);
}

bool PlayerTankController::IsPlayerTankController()
{
	return true;
}

void PlayerTankController::OnDamage(int dmg, Vect sourcePos)
{
	// add camera shake
	ScreenShaker::AddTrauma(dmg_shake_multiplier * (float)dmg);

	// update health bar
	int health;
	int maxHealth;
	p_tank->GetHealth(health, maxHealth);
	HUD::UpdateHealthBar(health, maxHealth);


	sourcePos;
}

void PlayerTankController::OnRespawn()
{
	// update health bar
	int health;
	int maxHealth;
	p_tank->GetHealth(health, maxHealth);
	HUD::UpdateHealthBar(maxHealth, maxHealth);
}

void PlayerTankController::FillMovementStruct()
{
	TankMovementInput inputStruct;

	// Rotation
	if (Keyboard::GetKeyState(turn_left))
	{
		inputStruct.TurnLeft = true;
		inputStruct.TurnRight = false;
	}
	else if (Keyboard::GetKeyState(turn_right))
	{
		inputStruct.TurnLeft = false;
		inputStruct.TurnRight = true;
	}
	else
	{
		inputStruct.TurnLeft = false;
		inputStruct.TurnRight = false;
	}

	// Translation
	if (Keyboard::GetKeyState(go_forward))
	{
		inputStruct.GoForward = true;
		inputStruct.GoBackward = true;
	}
	else if (Keyboard::GetKeyState(go_backward))
	{
		inputStruct.GoForward = false;
		inputStruct.GoBackward = true;
	}
	else
	{
		inputStruct.GoForward = false;
		inputStruct.GoBackward = false;
	}

	assert(p_tank);
	p_tank->SetInputStruct(inputStruct);
}

void PlayerTankController::OnDeath()
{
	p_scene->AddDeath();
}

void PlayerTankController::EnterScene()
{
	p_reticle->SubmitSceneEntry();

	Inputable::SubmitRegistration(primary_fire, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(secondary_fire, KeyEvent::KEY_PRESSED);

	Inputable::SubmitRegistration(go_forward, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(go_forward, KeyEvent::KEY_RELEASED);
	Inputable::SubmitRegistration(go_backward, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(go_backward, KeyEvent::KEY_RELEASED);
	Inputable::SubmitRegistration(turn_left, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(turn_left, KeyEvent::KEY_RELEASED);
	Inputable::SubmitRegistration(turn_right, KeyEvent::KEY_PRESSED);
	Inputable::SubmitRegistration(turn_right, KeyEvent::KEY_RELEASED);
}

void PlayerTankController::ExitScene()
{
	p_reticle->SubmitSceneExit();

	Inputable::SubmitDeregistration(primary_fire, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(secondary_fire, KeyEvent::KEY_PRESSED);

	Inputable::SubmitDeregistration(go_forward, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(go_forward, KeyEvent::KEY_RELEASED);
	Inputable::SubmitDeregistration(go_backward, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(go_backward, KeyEvent::KEY_RELEASED);
	Inputable::SubmitDeregistration(turn_left, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(turn_left, KeyEvent::KEY_RELEASED);
	Inputable::SubmitDeregistration(turn_right, KeyEvent::KEY_PRESSED);
	Inputable::SubmitDeregistration(turn_right, KeyEvent::KEY_RELEASED);
}

void PlayerTankController::KeyPressed(AZUL_MOUSE k)
{
	if (k == primary_fire) PrimaryFire();
	if (k == secondary_fire) SecondaryFire();
}

void PlayerTankController::KeyPressed(AZUL_KEY k)
{
	k;
	FillMovementStruct();
}

void PlayerTankController::KeyReleased(AZUL_KEY k)
{
	k;
	FillMovementStruct();
}
