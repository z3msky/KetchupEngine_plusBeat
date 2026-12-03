#ifndef BulletExpireAlarm_COMMAND_H
#define BulletExpireAlarm_COMMAND_H

#include "Alarm.h"

class BasicBullet;

class BulletExpireAlarm : public Alarm
{
public:
	BulletExpireAlarm(BasicBullet* b);
	BulletExpireAlarm(const BulletExpireAlarm&) = delete;
	BulletExpireAlarm& operator = (const BulletExpireAlarm&) = delete;
	~BulletExpireAlarm() {};

	void AlarmBehavior() override;

private:

	BasicBullet* p_bullet;

};

#endif 
