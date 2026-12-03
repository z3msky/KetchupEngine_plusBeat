#include <AzulCore.h>
#include <VectApp.h>

#include "LookAtCameraBehavior.h"
#include "CameraManager.h"
#include "CameraController.h"
#include "Entity.h"
#include "SceneManager.h"
#include "Scene.h"
#include "TimeManager.h"

LookAtCameraBehavior::LookAtCameraBehavior(CameraController* con, Entity* target, Vect pos)
	: CameraBehavior(con), p_target(target), m_pos(pos)
{

}

void LookAtCameraBehavior::UpdatePosLookat()
{

	Vect TargetLookAt = p_target->GetTransform().GetPos();

	float lerpAmount = TimeManager::GetFrameTime() * 4;
	if (lerpAmount > 1) lerpAmount = 1;

	p_con->m_currCamPos = m_pos;
	VectApp::Lerp(p_con->m_currCamLookat, p_con->m_currCamLookat, TargetLookAt, lerpAmount);
}