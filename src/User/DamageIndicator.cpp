#include "DamageIndicator.h"
#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "Tank.h"

DamageIndicator::DamageIndicator()
{
	pGObj_DamageIndicator = new GraphicsObject_TextureFlat(
		ModelManager::Get("unit_sphere"),
		ShaderManager::Get("textureFlat"),
		TextureManager::Get("red")
	);

	m_intensity = 1;

	m_offset = Matrix(TRANS, 0, 0, 1);
	m_rotTrans = Matrix(IDENTITY);
	m_scale = Matrix(SCALE, 0, 0, 0);

	SubmitSceneEntry();
}

DamageIndicator::~DamageIndicator()
{
	delete pGObj_DamageIndicator;
}

void DamageIndicator::EnterScene()
{

}

void DamageIndicator::ExitScene()
{

}

void DamageIndicator::SetTank(Tank* t)
{
	p_tank = t;
}

void DamageIndicator::AddDamage(int dmg, const Vect& sourcePos)
{
	m_intensity += 0.01f * (float)dmg;
	if (m_intensity > 1) m_intensity = 1;
	sourcePos;
}

void DamageIndicator::Update()
{
	assert(p_tank);

	float size = m_intensity * m_maxSize;

	m_rotTrans = m_offset * p_tank->GetTransform().GetRotTrans();
	m_scale = Matrix(SCALE, size, size, size);

	m_transform.SetRotTrans(m_rotTrans);
	m_transform.SetScale(m_scale);

	Matrix world = m_transform.GetWorld();
	pGObj_DamageIndicator->SetWorld(world);
}

void DamageIndicator::Draw()
{
	pGObj_DamageIndicator->Render(SceneManager::GetCurrentScene()->GetMainCam());
}