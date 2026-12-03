#include "Tank.h"
#include "Terrain.h"
#include "BasicGun.h"
#include "RocketGun.h"
#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "TimeManager.h"
#include "KeyEvent.h"
#include "TankController.h"
#include "TankMovementInput.h"
#include "Colors.h"
#include "Visualizer.h"
#include "ScreenShaker.h"
#include "Gauge.h"
#include "ScreenLog.h"
#include "BasicBulletFactory.h"
#include "Plane.h"
#include "Wall.h"
#include "Obstacle.h"

Tank::Tank()
	: m_velocity(0), p_controller(nullptr), p_nullController(new TankController(TeamID::ENEMY)), 
	m_health(m_spec.max_health),
	p_primaryGun(new BasicGun(this)), p_secondaryGun(new RocketGun(this))
{
	// create graphics objects
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_TankLight = new GraphicsObject_TextureLight(
		ModelManager::Get("tank"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("tank"),
		LightColor,
		LightPos);

	// Creating matrices for in-world placement
	float modelScale = 1;
	m_transform.SetScale(Matrix(SCALE, modelScale, modelScale, modelScale));

	m_respawn = Matrix(IDENTITY);
	Matrix world = m_transform.GetWorld();
	pGObj_TankLight->SetWorld(world);

	p_controller = p_nullController;
	SetColliderModel(pGObj_TankLight->getModel(), Collidable::VOLUME_TYPE::OBB);

	p_firingPlane = new Plane();
}

Tank::~Tank()
{
	delete p_primaryGun;
	delete p_secondaryGun;
	delete pGObj_TankLight;
	delete p_nullController;
	delete p_firingPlane;
}

const Plane& Tank::GetFiringPlane()
{
	return *p_firingPlane;
}

void Tank::Respawn()
{
	m_lastRotTrans = m_respawn;
	m_transform.SetRotTrans(m_respawn);

	m_health = m_spec.max_health;
}

void Tank::Death()
{
	p_controller->OnDeath();
	Respawn();
}

void Tank::AttachController(TankController* controller)
{
	p_controller = controller;
	p_controller->SetTank(this);

	m_team = p_controller->GetTeam();

	p_primaryGun->AttachController(controller);
	p_primaryGun->SetTeam(m_team);

	p_secondaryGun->AttachController(controller);
	p_secondaryGun->SetTeam(m_team);
}

const TankSpec& Tank::GetSpec()
{
	return m_spec;
}

void Tank::SetSpec(const TankSpec& spec)
{
	m_spec = spec;
}

void Tank::SetRespawn(Matrix spawn)
{
	m_respawn = spawn;
}

void Tank::SetTerrain(Terrain* t)
{
	p_terrain = t;
}

void Tank::GetHealth(int& health, int& max)
{
	health = m_health;
	max = m_spec.max_health;
}

void Tank::SetInputStruct(TankMovementInput in)
{
	m_moveInput = in;
}

void Tank::KeyPressed(AZUL_KEY k)
{
	if (k == AZUL_KEY::KEY_8)
	{
		BasicBulletFactory::RecallBullets();
	}
}

void Tank::Damage(int dmg, Vect sourcePos)
{
	assert(p_controller && "No tank controller");

	m_health -= dmg;
	p_controller->OnDamage(dmg, sourcePos);

	if (m_health <= 0) Death();
}

TeamID Tank::GetTeam()
{
	return m_team;
}

bool Tank::IsPlayerTank()
{
	assert(p_controller && "No tank controller");
	return p_controller->IsPlayerTankController();
}

void Tank::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
	Inputable::SubmitRegistration(AZUL_KEY::KEY_8, KeyEvent::KEY_PRESSED);

	Collidable::SetCollidableGroup<Tank>();
	Collidable::SubmitRegistration();

	Respawn();
}

void Tank::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
	Collidable::SubmitDeregistration();
	Inputable::SubmitDeregistration(AZUL_KEY::KEY_8, KeyEvent::KEY_PRESSED);
}

void Tank::Update()
{
	m_lastRotTrans = m_transform.GetRotTrans();
	float deltaTime = TimeManager::GetFrameTime();

	// Adjust rotation
	float timeRotAngle = m_spec.rot_ang * deltaTime;
	if (m_moveInput.TurnLeft) m_transform.SetRotTrans( Matrix(ROT_Y, timeRotAngle) * m_transform.GetRotTrans() );
	else if (m_moveInput.TurnRight) m_transform.SetRotTrans( Matrix(ROT_Y, -timeRotAngle) * m_transform.GetRotTrans() );

	// Calculate acceleration
	float accel = 0.0f;
	if (m_moveInput.GoForward) accel = m_spec.acceleration * deltaTime;
	else if (m_moveInput.GoBackward) accel = -m_spec.acceleration * deltaTime;
	else
	{
		// if no acceleration, decelerate based on weight
		accel = -(m_velocity * m_spec.weight * deltaTime);
	}

	// Calculate new velocity
	m_velocity += accel;
	if (m_velocity < -m_spec.max_velocity) m_velocity = -m_spec.max_velocity;
	if (m_velocity > m_spec.max_velocity) m_velocity = m_spec.max_velocity;

	// Translate with velocity
	float timeTransSpeed = m_velocity * deltaTime;
	m_transform.SetRotTrans(Matrix(TRANS, Vect(0, 0, timeTransSpeed)) * m_transform.GetRotTrans());

	Vect pos = m_transform.GetPos();
	Vect terrainPos;
	Vect terrainNormal;
	SceneManager::GetCurrentScene()->GetTerrain()->PosOnTerrain(pos, terrainPos, terrainNormal);
	
	p_firingPlane->Set(terrainPos + Vect(0, 0.5f, 0), terrainNormal);
	
	Vect fwd = m_transform.GetFwdVect();
	Vect left = terrainNormal.cross(fwd);
	fwd = left.cross(terrainNormal);
	Matrix newRot(ROT_ORIENT, fwd, terrainNormal);
	
	m_transform.SetRot(newRot);
	m_transform.SetPos(terrainPos);

	// Update Matrix
	Matrix world = m_transform.GetWorld();
	pGObj_TankLight->SetWorld(world);

	// update Collision
	UpdateCollisionData(world);
}

void Tank::BounceOff(Entity* other, bool bounceNoMatterWhat)
{
	other; bounceNoMatterWhat;
	//*

	m_transform.SetRotTrans(m_lastRotTrans);
	
	Vect meToOther = other->GetTransform().GetPos() - m_transform.GetPos();
	meToOther.norm();
	Vect fwd = m_transform.GetFwdVect();
	
	if (meToOther.dot(fwd) >= 0 || bounceNoMatterWhat) m_velocity = -m_velocity;
	if (IsPlayerTank()) ScreenShaker::AddTrauma(0.2f);

	//*/
}

void Tank::Collide(Tank* t)
{
	BounceOff(t);
}

void Tank::CollideTerrain()
{
}

void Tank::Collide(ColTestTank* t)
{
	t;
}

void Tank::Collide(Wall* w)
{
	BounceOff(w, true);
}

void Tank::Collide(Obstacle* o)
{
	BounceOff(o);
}

void Tank::Collide(BasicBullet* bullet)
{
	bullet;
}

void Tank::Draw()
{
	pGObj_TankLight->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Tank::PrimaryFire()
{
	p_primaryGun->Trigger();
}

void Tank::SecondaryFire()
{
	//p_secondaryGun->Trigger();
}