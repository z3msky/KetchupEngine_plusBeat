#include "BulletExpireAlarm.h"
#include "BasicBullet.h"

BulletExpireAlarm::BulletExpireAlarm(BasicBullet* b)
	: p_bullet(b)
{

}

void BulletExpireAlarm::AlarmBehavior()
{
	assert(p_bullet && "No bullet set in exp alarm");
	p_bullet->SubmitSceneExit();
}