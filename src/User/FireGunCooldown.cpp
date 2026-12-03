#include "FireGunCooldown.h"
#include "Gun.h"

FireGunCooldown::FireGunCooldown(Gun* gun)
	: p_gun(gun)
{
	assert(gun);
}

void FireGunCooldown::AlarmBehavior()
{
	p_gun->CooldownEnd();
}