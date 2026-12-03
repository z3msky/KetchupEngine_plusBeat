#ifndef PlayerTankController_H
#define PlayerTankController_H

#include "GameObject.h"
#include "TankController.h"

class AimReticle;
class Tank;
struct TankMovementInput;
class StageScene;

class PlayerTankController : public TankController, public GameObject
{
public:

	const AZUL_MOUSE primary_fire = AZUL_MOUSE::BUTTON_LEFT;
	const AZUL_MOUSE secondary_fire = AZUL_MOUSE::BUTTON_RIGHT;
	const AZUL_KEY turn_left = AZUL_KEY::KEY_A;
	const AZUL_KEY turn_right = AZUL_KEY::KEY_D;
	const AZUL_KEY go_forward = AZUL_KEY::KEY_W;
	const AZUL_KEY go_backward = AZUL_KEY::KEY_S;

	const float dmg_shake_multiplier = 0.08f;

	PlayerTankController() = delete;
	PlayerTankController(StageScene* scene);
	PlayerTankController(const PlayerTankController&) = delete;
	PlayerTankController& operator = (const PlayerTankController&) = delete;
	~PlayerTankController();

	void OnDeath() override;

	void SetTank(Tank* t) override;
	void OnDamage(int dmg, Vect sourcePos) override;
	void OnRespawn() override;

	Transform& GetTarget() override;
	bool IsTriggerPulled() override;
	bool IsPlayerTankController();

	void EnterScene() override;
	void ExitScene() override;

	void KeyPressed(AZUL_MOUSE k) override;
	void KeyPressed(AZUL_KEY k) override;
	void KeyReleased(AZUL_KEY k) override;

private:

	void FillMovementStruct();

	AimReticle* p_reticle;
	StageScene* p_scene;

};

#endif