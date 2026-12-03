#include <AzulCore.h>
#include <VectApp.h>

#include "FollowCameraBehavior.h"
#include "CameraManager.h"
#include "CameraController.h"
#include "Entity.h"
#include "SceneManager.h"
#include "Scene.h"
#include "TimeManager.h"

FollowCameraBehavior::FollowCameraBehavior(CameraController* con, Entity* target, Vect offset)
	: CameraBehavior(con), p_target(target), m_offset(offset)
{

}

void FollowCameraBehavior::UpdatePosLookat()
{

	Matrix ShipRotTrans = p_target->GetTransform().GetRotTrans();
	Vect shipPos = p_target->GetTransform().GetPos();
	
	Vect TargetCamPos = m_offset + shipPos;
	Vect TargetLookAt = Vect(0, 0, 0.0f) * ShipRotTrans;
	
	float lerpAmount = TimeManager::GetFrameTime() * 10;
	if (lerpAmount > 1) lerpAmount = 1;
	
	VectApp::Lerp(p_con->m_currCamPos, p_con->m_currCamPos, TargetCamPos, lerpAmount);
	VectApp::Lerp(p_con->m_currCamLookat, p_con->m_currCamLookat, TargetLookAt, lerpAmount);
}