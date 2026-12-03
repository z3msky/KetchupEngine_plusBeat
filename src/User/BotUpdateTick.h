#ifndef BotUpdateTick_H
#define BotUpdateTick_H

#include "Alarm.h"

class BotTankControllerBase;

class BotUpdateTick : public Alarm
{
public:
	BotUpdateTick() = delete;
	BotUpdateTick(BotTankControllerBase* con, float tickTime);
	BotUpdateTick(const BotUpdateTick&) = delete;
	BotUpdateTick& operator = (const BotUpdateTick&) = delete;
	~BotUpdateTick() {};

	void AlarmBehavior() override;

private:

	float m_tickTime;
	BotTankControllerBase* p_botController;

};

#endif 
