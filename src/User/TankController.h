#ifndef TankController_H
#define TankController_H

#include "Transform.h"
#include "Team.h"

class Tank;
struct TankMovementInput;

class TankController
{
public:

	TankController() = delete;
	TankController(TeamID team);
	TankController(const TankController&) = delete;
	TankController& operator = (const TankController&) = delete;
	virtual ~TankController() = default;

	virtual void SetTank(Tank* t);

	virtual Transform& GetTarget();
	virtual bool IsTriggerPulled();
	virtual bool IsPlayerTankController();
	TeamID GetTeam();

	void PrimaryFire();
	void SecondaryFire();

	virtual void OnAttach() {};
	virtual void OnDamage(int dmg, Vect sourcePos);
	virtual void OnDeath();
	virtual void OnRespawn();

protected:

	Tank* p_tank;
	TankMovementInput* p_inputStruct;

private:

	TeamID m_team;
	Transform m_defaultTarget;

};

#endif