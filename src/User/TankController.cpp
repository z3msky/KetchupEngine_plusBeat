#include "TankController.h"
#include "Tank.h"

TankController::TankController(TeamID team)
	: p_tank(nullptr), p_inputStruct(nullptr), m_team(team)
{
}

void TankController::SetTank(Tank* t)
{
	p_tank = t;
	OnAttach();
}

void TankController::OnDamage(int dmg, Vect sourcePos)
{
	dmg;
	sourcePos; 
}

void TankController::OnDeath()
{

}

void TankController::OnRespawn()
{

}

void TankController::PrimaryFire()
{
	assert(p_tank);
	p_tank->PrimaryFire();
}

void TankController::SecondaryFire()
{
	assert(p_tank);
	p_tank->SecondaryFire();
}

TeamID TankController::GetTeam()
{
	return m_team;
}

bool TankController::IsPlayerTankController()
{
	return false;
}

Transform& TankController::GetTarget()
{
	return m_defaultTarget;
}

bool TankController::IsTriggerPulled()
{
	return false;
}

