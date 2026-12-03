#include <AzulCore.h>
#include <VectApp.h>

#include "BeatCameraBehavior.h"
#include "CameraManager.h"
#include "CameraController.h"
#include "Entity.h"
#include "SceneManager.h"
#include "Scene.h"
#include "TimeManager.h"

BeatCameraBehavior::BeatCameraBehavior(CameraController* con, Vect camPos, Vect judgePos)
	: CameraBehavior(con), m_camPos(camPos), m_judgementPos(judgePos)
{

}

void BeatCameraBehavior::UpdatePosLookat()
{
	p_con->m_currCamPos = m_camPos;
	p_con->m_currCamLookat = m_judgementPos;
}