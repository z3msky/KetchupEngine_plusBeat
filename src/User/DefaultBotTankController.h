#ifndef BotTankController_H
#define BotTankController_H

#include "Entity.h"
#include "BotTankControllerBase.h"
#include "TankMovementInput.h"

class Tank;
class BotUpdateTick;
class StageScene;

class DefaultBotTankController : public BotTankControllerBase
{
public:

	const float m_fireRange = 200;

	const float m_reactionTime = 0.1f; // updates 10 times per second
	const float m_angleTolerance = 0.1f;
	const float m_distTolerance = 10;
	const float m_preferredDistance = 50;

	DefaultBotTankController() = delete;
	DefaultBotTankController(Entity* target, StageScene* scene);
	DefaultBotTankController(const DefaultBotTankController&) = delete;
	DefaultBotTankController& operator = (const DefaultBotTankController&) = delete;
	~DefaultBotTankController();

	void OnDeath() override;

	bool IsTriggerPulled() override;
	Transform& GetTarget() override;

	void UpdateInput() override;

private:

	Entity* p_target;
	bool m_triggerPulled;

	StageScene* p_scene;

	TankMovementInput m_input;

};

#endif