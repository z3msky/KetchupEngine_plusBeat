/*
#include "BattleScene.h"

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


BattleScene::BattleScene()
{
	// Create environment -----------------------------------------------------------------------------------------------

	SetTerrain("mainterrain");
	p_sb = new Skybox(TextureManager::Get("skybox"), 300);

}

BattleScene::~BattleScene()
{
	// Delete Environment -----------------------------------------------------------------------------------------------
	delete p_sb;
}

void BattleScene::Init()
{

	// Setup collision groups -----------------------------------------------------------------------------------------------

	// Set up environment -----------------------------------------------------------------------------------------------
	p_sb->SubmitSceneEntry();
	//p_sb->CenterAround(p_playerTank);

	// Set up camera -----------------------------------------------------------------------------------------------
}
void BattleScene::End()
{
	// Exit environment -----------------------------------------------------------------------------------------------
	p_sb->SubmitSceneExit();

}

void BattleScene::TopOfFrame()
{
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_GRAVE_ACCENT))
	{
		Scene* title = new TitleScene();
		SceneManager::SetNextScene(title);
	}
}

//*/