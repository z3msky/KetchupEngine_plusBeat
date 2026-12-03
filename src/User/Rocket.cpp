#include "Rocket.h"
#include "RocketFactory.h"
#include "BulletExpireAlarm.h"

#include "TimeManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "KeyEvent.h"
#include "Visualizer.h"

Rocket::Rocket()
	: p_currBehavior(nullptr), m_velocity(m_climbSpeed)
{
	// Create Graphics object
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_RocketLight = new GraphicsObject_TextureLight(
		ModelManager::Get("rocket"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("rocket"),
		LightColor,
		LightPos);

	// Set up transform
	m_transform.SetScale(Matrix(SCALE, 1, 1, 1));
	m_transform.SetRotTrans(Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 20, 0));

	Matrix world = m_transform.GetWorld();
	pGObj_RocketLight->SetWorld(world);


	// Enter Scene
	SubmitSceneEntry();
}

Rocket::~Rocket()
{
	delete pGObj_RocketLight;
}

void Rocket::SetTarget(Vect targPos)
{
	m_targetPos = targPos;
}

void Rocket::SetBehavior(RocketBehavior* b)
{
	p_currBehavior = b;
}

void Rocket::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();


	//Collidable::SetCollidableGroup<Rocket>();
	//Collidable::SubmitRegistration();
}

void Rocket::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
	//Collidable::SubmitDeregistration();

	RocketFactory::Recycle(this);
}

void Rocket::Update()
{
	assert(p_currBehavior && "RocketBehavior not set!");

	p_currBehavior->Update(this);
	p_currBehavior = p_currBehavior->NextBehavior(this);

	Visualizer::ShowPipe(m_transform.GetPos(), m_transform.GetPos() + m_transform.GetFwdVect(), 0.01f);

	Matrix world = m_transform.GetWorld();
	pGObj_RocketLight->SetWorld(world);
}

void Rocket::Collide(Tank* tank)
{
	tank;
}

void Rocket::Draw()
{
	pGObj_RocketLight->Render(SceneManager::GetCurrentScene()->GetMainCam());
}
