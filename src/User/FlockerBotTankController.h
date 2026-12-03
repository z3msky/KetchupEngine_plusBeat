#ifndef AITankController_H
#define AITankController_H

#include "BotTankControllerBase.h"

class Tank;
class BotUpdateTick;
struct TankMovementInput;

class FlockerBotTankController : public BotTankControllerBase
{
public:

	FlockerBotTankController(Entity* target);
	FlockerBotTankController(const FlockerBotTankController&) = delete;
	FlockerBotTankController& operator = (const FlockerBotTankController&);
	~FlockerBotTankController();

	bool IsTriggerPulled() override;
	//Transform& GetTarget() override;

	void UpdateInput();

private:

	Entity* p_target;

};

#endif