#include <VectApp.h>
#include "CameraController.h"
#include "SceneManager.h"
#include "Scene.h"
#include "CameraManager.h"
#include "TimeManager.h"
#include "FollowCameraBehavior.h"
#include "GodCameraBehavior.h"
#include "Entity.h"
#include "KeyEvent.h"
#include "ScreenShaker.h"
#include "Ketchup.h"

CameraController::CameraController()
	: m_currCamPos(0, 4, -6), m_currCamUp(0, 1, 0), m_currCamLookat(0, 0, 5)
{
	m_behaviorIndex = 0;
	p_nullBehavior = new CameraBehavior(this);
	p_behavior = p_nullBehavior;
}

CameraController::~CameraController()
{
	delete p_nullBehavior;
	ScreenShaker::Free();
}

void CameraController::EnterScene()
{
	Updatable::SubmitRegistration();
	Inputable::SubmitRegistration(AZUL_KEY::KEY_0, KeyEvent::KEY_PRESSED);
}

void CameraController::ExitScene()
{
	Updatable::SubmitDeregistration();
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_0, KeyEvent::KEY_PRESSED);
}

void CameraController::KeyPressed(AZUL_KEY k)
{
	if (k == AZUL_KEY::KEY_0) SwitchBehavior();
}

void CameraController::AddBehavior(CameraBehavior* b)
{
	m_behaviors.push_back(b);
	m_behaviorIndex = m_behaviors.size() - 1;
	p_behavior = m_behaviors[m_behaviorIndex];
}

void CameraController::SwitchBehavior()
{
	if (m_behaviors.size())
	{
		m_behaviorIndex++;
		if (m_behaviorIndex >= (int)m_behaviors.size()) m_behaviorIndex = 0;

		p_behavior = m_behaviors[m_behaviorIndex];
	}
}

void CameraController::Update()
{
	p_behavior->UpdatePosLookat();
	
	Vect fwd = m_currCamLookat - m_currCamPos;
	fwd.norm();
	Vect up(0, 1, 0);
	Vect left = up.cross(fwd);
	up = fwd.cross(left);
	
	Vect shake = ScreenShaker::GetShake();
	
	Matrix pitch(ROT_AXIS_ANGLE, left, m_maxPitch * shake.X());
	Matrix yaw(ROT_AXIS_ANGLE, up, m_maxYaw * shake.Y());
	Matrix roll(ROT_AXIS_ANGLE, fwd, m_maxYaw * shake.Z());
	
	Matrix all = pitch * yaw * roll;
	fwd *= all;
	
	m_currCamLookat = m_currCamPos + fwd;
	
	Camera* mCam = SceneManager::GetCurrentScene()->GetMainCam();
	mCam->setOrientAndPosition(Vect(0, 1, 0), m_currCamLookat, m_currCamPos);
	mCam->updateCamera();
}