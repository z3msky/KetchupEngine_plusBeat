#include "RotatingSkybox.h"

#include "TimeManager.h"

RotatingSkybox::RotatingSkybox(Texture* tex, float len, float rotSpeed)
	: Skybox(tex, len), m_rotSpeed(rotSpeed)
{

}

RotatingSkybox::~RotatingSkybox()
{
}

void RotatingSkybox::SetRotSpeed(float speed)
{
	m_rotSpeed = speed;
}

void RotatingSkybox::Update()
{
	float rotAmt = m_rotSpeed * TimeManager::GetFrameTime();

	Matrix rt = m_transform.GetRotTrans();
	rt *= Matrix(ROT_Y, rotAmt);
	m_transform.SetRotTrans(rt);

	Matrix world = m_transform.GetWorld();
	pGObj_Skybox->SetWorld(world);
}