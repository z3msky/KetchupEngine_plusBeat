#ifndef BotTankControllerBase_H
#define BotTankControllerBase_H

#include "Entity.h"
#include "TankController.h"

class Tank;
class BotUpdateTick;
struct TankMovementInput;

class BotTankControllerBase : public TankController, public GameObject
{
public:

	const float m_reactionTime = 0.1f; // updates 10 times per second

	BotTankControllerBase();
	BotTankControllerBase(const BotTankControllerBase&) = delete;
	BotTankControllerBase& operator = (const BotTankControllerBase&) = delete;
	virtual ~BotTankControllerBase();

	void EnterScene() override;
	void ExitScene() override;

	virtual void UpdateInput() = 0;

private:

	BotUpdateTick* p_tickAlarm;

};

#endif