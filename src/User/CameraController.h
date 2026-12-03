#ifndef FOLLOWCAMERACONTROLLER_H
#define FOLLOWCAMERACONTROLLER_H


#include <AzulCore.h>
#include <vector>

#include "GameObject.h"

class Entity;
class CameraBehavior;

class CameraController : public GameObject
{
public:

	const float m_maxRoll = 0.1f;
	const float m_maxYaw = 0.07f;
	const float m_maxPitch = 0.05f;

	using BehaviorCollection = std::vector<CameraBehavior*>;

	CameraController();
	CameraController(const CameraController&) = delete;
	CameraController& operator = (const CameraController&) = delete;
	~CameraController();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void AddBehavior(CameraBehavior* b);
	void SwitchBehavior();

	void KeyPressed(AZUL_KEY k) override;


private:

	friend class LookAtCameraBehavior;
	friend class FollowCameraBehavior;
	friend class GodCameraBehavior;
	friend class BeatCameraBehavior;

	int m_behaviorIndex;
	CameraBehavior* p_behavior;
	CameraBehavior* p_nullBehavior;
	BehaviorCollection m_behaviors;

	Vect m_currCamPos;
	Vect m_currCamUp;
	Vect m_currCamLookat;
	
};

#endif