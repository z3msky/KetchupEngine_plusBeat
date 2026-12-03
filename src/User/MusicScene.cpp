#include "MusicScene.h"

#include "SoundManager.h"

#include "CameraController.h"
#include "GodCameraBehavior.h"
#include "BeatCameraBehavior.h"

#include "TextureManager.h"
#include "SceneManager.h"
#include "GameReportScene.h"
#include "GameSongFinishedBehavior.h"
#include "Scene.h"
#include "Skybox.h"
#include "SongPlayer.h"
#include "MidiReader.h"
#include "MusicScoreManager.h"
#include "PauseMenu.h"
#include "Lane.h"

MusicScene::MusicScene(std::string mapName)
	: m_mapName(mapName), p_cameraCon(nullptr), p_songCam(nullptr), p_godCam(nullptr)
{
	p_songPlayer = new SongPlayer();
	p_scoreManager = new MusicScoreManager(new GameReportScene(), m_mapName);

	p_pauseMenu = new PauseMenu(p_songPlayer, mapName);
	p_pauseMenu->SetRelX(0.025f);
	p_pauseMenu->SetRelY(0.05f);
	p_pauseMenu->SetRelH(0.9f);
	p_pauseMenu->SetRelW(0.95f);

	p_lanes[0] = new Lane(p_songPlayer, p_scoreManager, AZUL_KEY::KEY_A, Matrix(TRANS, Vect(1.8f, 0, 0)), 490);
	p_lanes[1] = new Lane(p_songPlayer, p_scoreManager, AZUL_KEY::KEY_S, Matrix(TRANS, Vect(0.6f, 0, 0)), 590);
	p_lanes[2] = new Lane(p_songPlayer, p_scoreManager, AZUL_KEY::KEY_D, Matrix(TRANS, Vect(-0.6f, 0, 0)), 690);
	p_lanes[3] = new Lane(p_songPlayer, p_scoreManager, AZUL_KEY::KEY_F, Matrix(TRANS, Vect(-1.8f, 0, 0)), 790);

	p_midiReader = new MidiReader();
	for each (Lane * lane in p_lanes)
	{
		p_midiReader->AddLane(lane);
	}

	p_sb = new Skybox(TextureManager::Get("skybox"), 5000);

	p_cameraCon = new CameraController();
	p_songCam = new BeatCameraBehavior(p_cameraCon, Vect(0, 4, -6), Vect(0, 0, 5));
	p_godCam = new GodCameraBehavior(p_cameraCon);
}


void MusicScene::Init()
{
	// Pre-load sounds
	SoundManager::Load("Sounds/hit.wav");
	SoundManager::Load("Sounds/hold.wav");

	std::string songDir = "Maps/" + m_mapName;

	p_sb->GetTransform().SetRotTrans(Matrix(ROT_Y, 3));
	p_sb->SubmitSceneEntry();

	// Setup Camera
	p_cameraCon->AddBehavior(p_songCam);
	//p_cameraCon->AddBehavior(p_godCam);
	p_cameraCon->SubmitSceneEntry();

	// Setup Song
	p_songPlayer->LoadSong(songDir + "/song.wav");
	p_songPlayer->SetSongFinishedBehavior(new GameSongFinishedBehavior(p_scoreManager));
	p_songPlayer->SubmitSceneEntry();

	// Setup Lanes
	p_midiReader->SetupLanes(songDir + "/lanes.mid");

	for each (Lane * lane in p_lanes)
	{
		lane->SubmitSceneEntry();
	}

	p_scoreManager->SubmitSceneEntry();
	p_pauseMenu->SubmitSceneEntry();
	p_songPlayer->Play();
}

void MusicScene::End()
{
	p_sb->SubmitSceneExit();
	p_pauseMenu->SubmitSceneExit();
	p_scoreManager->SubmitSceneExit();

	for each (Lane * lane in p_lanes)
	{
		lane->SubmitSceneExit();
	}
	
	p_cameraCon->SubmitSceneExit();
}

void MusicScene::TopOfFrame()
{
	p_songPlayer->UpdateTime();
}

MusicScene::~MusicScene()
{
	delete p_sb;

	delete p_midiReader;
	delete p_songPlayer;
	delete p_scoreManager;

	delete p_lanes[0];
	delete p_lanes[1];
	delete p_lanes[2];
	delete p_lanes[3];

	delete p_cameraCon;
	delete p_songCam;
	delete p_godCam;

	delete p_pauseMenu;
}