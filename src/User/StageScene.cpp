#include "StageScene.h"

#include "TerrainManager.h"
#include "TextureManager.h"
#include "AimReticle.h"
#include "Tank.h"
#include "PlayerTankController.h"
#include "DefaultBotTankController.h"
#include "BotFlock.h"
#include "WorldPlane.h"
#include "Skybox.h"
#include "Terrain.h"
#include "CameraController.h"
#include "FollowCameraBehavior.h"
#include "GodCameraBehavior.h"
#include "BasicBulletFactory.h"
#include "BasicBullet.h"
#include "RocketFactory.h"
#include "ScreenShaker.h"
#include "ScreenLog.h"
#include "HUD.h"
#include "Track.h"
#include "TrackBuilder.h"
#include "TrackDefiner.h"
#include "SceneChangeTrigger.h"
#include "Wall.h"
#include "PostObstacle.h"
#include "TitleScene.h"
#include "GoBackSign.h"


StageScene::StageScene()
{
	// Create environment -----------------------------------------------------------------------------------------------
	SetTerrain("mainterrain");
	p_sb = new Skybox(TextureManager::Get("skybox"), 300);

	p_goBack = new GoBackSign("title", "Myanmar30");
	p_goBack->SetRelX(0.5f);
	p_goBack->SetRelY(0.1f);
	p_goBack->SetRelH(0.1f);
	p_goBack->SetRelW(0.6f);

	Terrain* stageTerrain = GetTerrain();
	float halflen = 0.5f * stageTerrain->GetSideLength();
	float y = stageTerrain->GetMinHeight();

	p_walls[0] = new Wall(TextureManager::Get("wall"), Vect(halflen, y, halflen), Vect(-halflen, y, halflen), 2, 1.0f);
	p_walls[1] = new Wall(TextureManager::Get("wall"), Vect(halflen, y, -halflen), Vect(-halflen, y, -halflen), 2, 1.0f);
	p_walls[2] = new Wall(TextureManager::Get("wall"), Vect(-halflen, y, halflen), Vect(-halflen, y, -halflen), 2, 1.0f);
	p_walls[3] = new Wall(TextureManager::Get("wall"), Vect(halflen, y, halflen), Vect(halflen, y, -halflen), 2, 1.0f);

	p_walls[4] = new Wall(TextureManager::Get("wall"), Vect(3, y + 3, 5), Vect(-1, y + 2, 3), 2, 1.0f);

	p_post[0] = new PostObstacle();
	p_post[0]->GetTransform().SetRotTrans(Matrix(ROT_X, 0.2f) * Matrix(ROT_Y, 0.4f) * Matrix(TRANS, Vect(7, y+2, -2)));
	p_post[1] = new PostObstacle();
	p_post[1]->GetTransform().SetRotTrans(Matrix(ROT_X, 0.2f) * Matrix(ROT_Y, 0.4f) * Matrix(TRANS, Vect(3, y+2, -8)));

	Vect colPos(-5, 0, -5);
	Vect tmpVec(0, 0, 0);
	stageTerrain->PosOnTerrain(colPos, colPos, tmpVec);

	// Create Tanks -----------------------------------------------------------------------------------------------
	p_playerTank = new Tank();
	p_playerController = new PlayerTankController(this);

	for (int i = 0; i < 3; i++)
	{
		p_botTanks[i] = new Tank();
		p_botControllers[i] = new DefaultBotTankController(p_playerTank, this);
	}

	// Create camera
	p_camController = new CameraController();
	p_godCam = new GodCameraBehavior(p_camController);
	p_followCam = new FollowCameraBehavior(p_camController, p_playerTank, Vect(0, 10, -15));

}

StageScene::~StageScene()
{
	delete p_goBack;

	// Delete Environment -----------------------------------------------------------------------------------------------
	delete p_sb;

	for (int i = 0; i < 5; i++)
	{
		delete p_walls[i];
	}

	delete p_post[0];
	delete p_post[1];

	// Delete Tanks -----------------------------------------------------------------------------------------------
	delete p_playerTank;
	delete p_playerController;

	for (int i = 0; i < 3; i++)
	{
		delete p_botTanks[i];
		delete p_botControllers[i];
	}

	// Delete Cameras -----------------------------------------------------------------------------------------------
	delete p_camController;
	delete p_followCam;
	delete p_godCam;

	// Memory cleanup
	BasicBulletFactory::Free();
	HUD::Free();
	ScreenShaker::Free();
}

void StageScene::Init()
{
	m_kills = 0;
	m_deaths = 0;
	p_goBack->SubmitSceneEntry();
	UpdateScore();

	// Setup collision groups -----------------------------------------------------------------------------------------------
	SetCollisionPair<Tank, BasicBullet>();
	
	SetCollisionPair<Tank, Wall>();
	SetCollisionPair<BasicBullet, Wall>();
	SetCollisionPair<Tank, Obstacle>();
	
	SetCollisionSelf<Tank>();
	
	SetCollisionTerrain<Tank>();
	SetCollisionTerrain<BasicBullet>();

	// Set up environment -----------------------------------------------------------------------------------------------
	p_sb->SubmitSceneEntry();
	p_sb->CenterAround(p_playerTank);

	for (int i = 0; i < 5; i++)
	{
		p_walls[i]->SubmitSceneEntry();
	}

	p_post[0]->SubmitSceneEntry();
	p_post[1]->SubmitSceneEntry();

	// Set up tanks -----------------------------------------------------------------------------------------------
	p_playerTank->SetRespawn(Matrix(IDENTITY));
	p_playerTank->SetTerrain(GetTerrain());
	p_playerTank->AttachController(p_playerController);
	p_playerTank->SubmitSceneEntry();
	p_playerController->SubmitSceneEntry();

	//p_botTanks[0]->SetRespawn(Matrix(TRANS, Vect(-25, 5, 25)));
	//p_botTanks[1]->SetRespawn(Matrix(TRANS, Vect(25, 5, 25)));
	//p_botTanks[2]->SetRespawn(Matrix(TRANS, Vect(25, 5, -25)));

	p_botTanks[0]->SetRespawn(Matrix(TRANS, Vect(-5, 5, 8)));
	p_botTanks[1]->SetRespawn(Matrix(TRANS, Vect(-7, 5, 0)));
	p_botTanks[2]->SetRespawn(Matrix(TRANS, Vect(-9, 5, -8)));

	for (int i = 0; i < 3; i++)
	{
		p_botTanks[i]->SetTerrain(GetTerrain());
		p_botTanks[i]->AttachController(p_botControllers[i]);
		p_botTanks[i]->SubmitSceneEntry();
		p_botControllers[i]->SubmitSceneEntry();
	}

	// Set up camera -----------------------------------------------------------------------------------------------
	p_camController->AddBehavior(p_godCam);
	p_camController->SubmitSceneEntry();
	p_camController->AddBehavior(p_followCam);

	// Set up various things -----------------------------------------------------------------------------------------------
	HUD::AllEnterScene();
	ScreenShaker::Instance()->SubmitSceneEntry();
}

void StageScene::UpdateScore()
{
	std::string str = "Kills: " + std::to_string(m_kills) + "\nDeaths: " + std::to_string(m_deaths) + "\n";
	p_goBack->SetTextBeforeMessage(str);
}

void StageScene::AddKill()
{
	m_kills++;
	UpdateScore();
}

void StageScene::AddDeath()
{
	m_deaths++;
	UpdateScore();
}

void StageScene::End()
{
	// Exit environment -----------------------------------------------------------------------------------------------
	p_sb->SubmitSceneExit();
	p_goBack->SubmitSceneExit();

	for (int i = 0; i < 5; i++)
	{
		p_walls[i]->SubmitSceneExit();
	}

	p_post[0]->SubmitSceneExit();
	p_post[1]->SubmitSceneExit();

	// Exit tanks -----------------------------------------------------------------------------------------------
	p_playerTank->SubmitSceneExit();

	for (int i = 0; i < 3; i++)
	{
		p_botTanks[i]->SubmitSceneExit();
		p_botControllers[i]->SubmitSceneExit();
	}

	// Exit camera -----------------------------------------------------------------------------------------------
	p_camController->SubmitSceneExit();

	// Shutdown -----------------------------------------------------------------------------------------------
	BasicBulletFactory::RecallBullets();
	RocketFactory::Free();
	ScreenShaker::Instance()->SubmitSceneExit();
	HUD::AllExitScene();

}

void StageScene::TopOfFrame()
{
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_GRAVE_ACCENT))
	{
		Scene* title = new TitleScene();
		SceneManager::SetNextScene(title);
	}
}