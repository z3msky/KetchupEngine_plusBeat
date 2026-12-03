#include "Obstacle.h"

#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "KeyEvent.h"

Obstacle::Obstacle()
	: pGObj_Obstacle(nullptr)
{
}

Obstacle::~Obstacle()
{
	delete pGObj_Obstacle;
}

void Obstacle::EnterScene()
{
	SetupGObj();

	assert("No GObj set for obstacle" && pGObj_Obstacle);
	SetColliderModel(pGObj_Obstacle->getModel(), Collidable::VOLUME_TYPE::OBB);
	Matrix world = m_transform.GetWorld();
	pGObj_Obstacle->SetWorld(world);
	UpdateCollisionData(world);

	Drawable::SubmitRegistration();

	Collidable::SetCollidableGroup<Obstacle>();
	Collidable::SubmitRegistration();
}

void Obstacle::ExitScene()
{
	Drawable::SubmitDeregistration();
	Collidable::SubmitDeregistration();
}

void Obstacle::Collide(Tank* tank)
{
	tank;
}

void Obstacle::Collide(BasicBullet* bullet)
{
	bullet;
}

void Obstacle::Draw()
{
	pGObj_Obstacle->Render(SceneManager::GetCurrentScene()->GetMainCam());
}