#ifndef FireGunCooldown_COMMAND_H
#define FireGunCooldown_COMMAND_H

#include "Alarm.h"

class Gun;

class FireGunCooldown : public Alarm
{
public:
	FireGunCooldown() = delete;
	FireGunCooldown(Gun* gun);
	FireGunCooldown(const FireGunCooldown&) = delete;
	FireGunCooldown& operator = (const FireGunCooldown&) = delete;
	~FireGunCooldown() {};

	void AlarmBehavior() override;

private:

	Gun* p_gun;

};

#endif 
