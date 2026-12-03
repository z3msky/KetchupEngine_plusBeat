#include "BasicBullet.h"
#include "BasicBulletFactory.h"
#include "BulletExpireAlarm.h"

#include "Tank.h"
#include "Wall.h"
#include "TimeManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "KeyEvent.h"

#include "Visualizer.h"

BasicBullet::BasicBullet()
{
	// Create Graphics object
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_BasicBulletLight = new GraphicsObject_TextureLight(
		ModelManager::Get("bullet"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("bullet"),
		LightColor,
		LightPos);

	// Set up transform
	m_transform.SetScale(Matrix(SCALE, 1, 1, 1));
	m_transform.SetRotTrans(Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 1, 0));

	Matrix world = m_transform.GetWorld();
	pGObj_BasicBulletLight->SetWorld(world);

	p_expireAlarm = new BulletExpireAlarm(this);

	SetColliderModel(pGObj_BasicBulletLight->getModel(), Collidable::VOLUME_TYPE::OBB);
	Collidable::SetCollidableGroup<BasicBullet>();
}

BasicBullet::~BasicBullet()
{
	delete pGObj_BasicBulletLight;
	delete p_expireAlarm;
}

void BasicBullet::SetTeam(TeamID team)
{
	m_team = team;
}

void BasicBullet::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
	Collidable::SubmitRegistration();

	p_expireAlarm->SubmitRegistration(1.0f);
}

void BasicBullet::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
	Collidable::SubmitDeregistration();
	if (p_expireAlarm->isRegisteredOrPending()) p_expireAlarm->SubmitDeregistration();

	BasicBulletFactory::Recycle(this);
}

void BasicBullet::Update()
{
	Matrix mov = Matrix(TRANS, Vect(0, 0, m_bulletSpeed * TimeManager::GetFrameTime()));
	m_transform.SetRotTrans( mov * m_transform.GetRotTrans() );


	Matrix world = m_transform.GetWorld();
	pGObj_BasicBulletLight->SetWorld(world);

	UpdateCollisionData(world);
}

void BasicBullet::Collide(Tank* tank)
{
	if (m_team != tank->GetTeam())
	{
		tank->Damage(m_damage, m_transform.GetPos());
		SubmitSceneExit();
	}
}

void BasicBullet::Collide(Wall* wall)
{
	wall;
	SubmitSceneExit();
}

void BasicBullet::CollideTerrain()
{
	//Trace::out("Collide\n");
	SubmitSceneExit();
}

void BasicBullet::Draw()
{
	pGObj_BasicBulletLight->Render(SceneManager::GetCurrentScene()->GetMainCam());
	//Visualizer::ShowBSphere(GetCollisionVolume());
}
