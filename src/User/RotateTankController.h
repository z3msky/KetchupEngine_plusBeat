#ifndef BotTankController_H
#define BotTankController_H

#include "TankController.h"


class RotateTankController : public TankController
{
public:

	RotateTankController();
	RotateTankController(const RotateTankController&) = delete;
	RotateTankController& operator = (const RotateTankController&) = delete;
	~RotateTankController();

	bool IsTriggerPulled() override;
	Transform& GetTarget() override;

	void OnAttach() override;

private:

	bool m_triggerPulled;
	Transform m_target;

};

#endif