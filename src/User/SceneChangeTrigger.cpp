#include "SceneChangeTrigger.h"

#include "ModelManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "SceneManager.h"
#include "CameraManager.h"
#include "TimeManager.h"
#include "SceneManager.h"
#include "KeyEvent.h"

#include "CustomizeTankScene.h"
#include "DemoScene.h"
#include "StageScene.h"

SceneChangeTrigger::SceneChangeTrigger()
{
	privInit(TextureManager::Get("red"));
}

SceneChangeTrigger::SceneChangeTrigger(Texture* tex)
{
	privInit(tex);
}

void SceneChangeTrigger::privInit(Texture* tex)
{
	m_targetScene = SceneID::NO_SCENE;

	// GObj
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);

	p_triggerobj = new GraphicsObject_TextureLight(
		ModelManager::Get("unit_sphere"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("white"),
		LightColor,
		LightPos
	);

	p_signobj = new GraphicsObject_TextureLight(
		ModelManager::Get("plane"),
		ShaderManager::Get("textureLight"),
		tex,
		LightColor,
		LightPos
	);

	// Collision
	SetColliderModel(p_triggerobj->getModel(), Collidable::VOLUME_TYPE::BSPHERE);

	// init world
	m_transform.SetRotTrans(Matrix(TRANS, Vect(0, 0.5f, 0)));
	UpdateTransform();


	SubmitSceneEntry();
}

SceneChangeTrigger::~SceneChangeTrigger()
{
	delete p_triggerobj;
	delete p_signobj;
}

void SceneChangeTrigger::SetTargetScene(SceneChangeTrigger::SceneID sceneID)
{
	m_targetScene = sceneID;
}

void SceneChangeTrigger::GoToNextScene()
{
	assert(m_targetScene != SceneID::NO_SCENE && "Scene must be set to trigger SceneChangeTrigger");

	Scene* sceneToStart = nullptr;

	switch (m_targetScene)
	{
	case SceneID::LEVEL_1:
		sceneToStart = new StageScene();
		break;
	case SceneID::LEVEL_2:
		sceneToStart = new DemoScene();
		break;
	case SceneID::CUSTOMIZE:
		sceneToStart = new CustomizeTankScene();
		break;
	default:
		assert(false && "Invalid target scene");
		break;
	}

	SceneManager::SetNextScene(sceneToStart);
}

void SceneChangeTrigger::UpdateTransform()
{
	Matrix origWorld = m_transform.GetWorld();

	Matrix world = Matrix(TRANS, Vect(0, 0.5, 0)) * Matrix(SCALE, 10, 10, 10) * origWorld;
	p_triggerobj->SetWorld(world);
	UpdateCollisionData(world);

	world = Matrix(SCALE, 2, 2, 2) * Matrix(ROT_X, -3.1415f / 2.0f) * Matrix(TRANS, Vect(0, 2.5, 0)) * Matrix(SCALE, 10, 10, 10) * origWorld;
	p_signobj->SetWorld(world);
}

void SceneChangeTrigger::EnterScene()
{
	Drawable::SubmitRegistration();

	Collidable::SetCollidableGroup<SceneChangeTrigger>();
	Collidable::SubmitRegistration();
}

void SceneChangeTrigger::ExitScene()
{
	Drawable::SubmitDeregistration();
	Collidable::SubmitDeregistration();
}

void SceneChangeTrigger::Draw()
{
	p_triggerobj->Render(SceneManager::GetCurrentScene()->GetMainCam());
	p_signobj->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void SceneChangeTrigger::Collide(Tank* tank)
{
	tank;
	GoToNextScene();
}
