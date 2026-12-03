#include <AzulCore.h>
#include <VectApp.h>

#include "GodCameraBehavior.h"
#include "CameraManager.h"
#include "CameraController.h"
#include "Entity.h"
#include "SceneManager.h"
#include "Scene.h"
#include "TimeManager.h"

GodCameraBehavior::GodCameraBehavior(CameraController* con)
	: CameraBehavior(con)
{

}

void GodCameraBehavior::TranslateLeftRight(float delta)
{
	Vect fwd = p_con->m_currCamLookat - p_con->m_currCamPos;
	fwd.norm();

	Vect left = Vect(0, 1, 0).cross(fwd);

	Vect tVect = left * delta;

	Matrix trans(TRANS, tVect);
	p_con->m_currCamPos *= trans;
	p_con->m_currCamLookat = p_con->m_currCamPos + fwd;
}
void GodCameraBehavior::TranslateFwdBack(float delta)
{
	Vect fwd = p_con->m_currCamLookat - p_con->m_currCamPos;
	fwd.norm();


	Vect tVect = fwd * delta;

	Matrix trans(TRANS, tVect);
	p_con->m_currCamPos *= trans;
	p_con->m_currCamLookat = p_con->m_currCamPos + fwd;
}

void GodCameraBehavior::TiltUpDown(float ang)
{
	Vect fwd = p_con->m_currCamLookat - p_con->m_currCamPos;
	fwd.norm();

	Vect left = Vect(0, 1, 0).cross(fwd);

	Matrix rot(ROT_AXIS_ANGLE, left, -ang);

	fwd *= rot;

	p_con->m_currCamLookat = p_con->m_currCamPos + fwd;

}
void GodCameraBehavior::TurnLeftRight(float ang)
{
	Vect fwd = p_con->m_currCamLookat - p_con->m_currCamPos;
	fwd.norm();

	Vect left = Vect(0, 1, 0).cross(fwd);

	Vect up = fwd.cross(left);

	Matrix rot(ROT_AXIS_ANGLE, up, -ang);

	fwd *= rot;

	p_con->m_currCamLookat = p_con->m_currCamPos + fwd;
}

void GodCameraBehavior::UpdatePosLookat()
{
	float deltaTime = TimeManager::GetFrameTime();

	float camSpeed = 20.0f * deltaTime;
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_I))
	{
		TranslateFwdBack(camSpeed);
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_K))
	{
		TranslateFwdBack(-camSpeed);
	}

	if (Keyboard::GetKeyState(AZUL_KEY::KEY_L))
	{
		TranslateLeftRight(-camSpeed);
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_J))
	{
		TranslateLeftRight(camSpeed);
	}

	float m_rotSpeed = 1.0f * deltaTime;
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_ARROW_RIGHT))
	{
		TurnLeftRight(m_rotSpeed);
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_ARROW_LEFT))
	{
		TurnLeftRight(-m_rotSpeed);
	}

	if (Keyboard::GetKeyState(AZUL_KEY::KEY_ARROW_UP))
	{
		TiltUpDown(m_rotSpeed);
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_ARROW_DOWN))
	{
		TiltUpDown(-m_rotSpeed);
	}
}