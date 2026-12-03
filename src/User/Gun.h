#ifndef Gun_H
#define Gun_H

#include <AzulCore.h>

#include "Entity.h"
#include "Team.h"

class FireGunCooldown;
class TankController;

class Gun
{
public:

	enum class FireState { IDLE, COOLDOWN };

	Gun() = delete;
	Gun(Entity* bulletSource);
	Gun(const Gun&) = delete;
	Gun& operator = (const Gun&) = delete;
	virtual ~Gun();

	void AttachController(TankController* con);
	void SetTarget(Entity* target);
	void SetTeam(TeamID team);

	void Trigger();
	void CooldownEnd();

	enum class FireMode { AUTO, SEMIAUTO, BOTH };

	struct GunSpec
	{
		Gun::FireMode firemode = Gun::FireMode::AUTO;
		float cooldown = 0.4f;
	};

protected:

	virtual void FireBullet(Transform* source, Transform* target) = 0;
	GunSpec m_spec;
	TeamID m_team;

private:

	FireMode m_fireMode;
	FireState m_fireState;

	FireGunCooldown* p_cooldown;
	Entity* p_bulletSource;
	Entity* p_target;
	TankController* p_controller;

};

#endif