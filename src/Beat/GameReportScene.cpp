#include "GameReportScene.h"

#include "Skybox.h"
#include "TextureManager.h"
#include "ScoreReport.h"
#include "SongMetadata.h"


GameReportScene::GameReportScene()
	: p_meta(nullptr)
{
	p_sb = new Skybox(TextureManager::Get("skybox"), 5000);
	p_reportDisplay = new ScoreReport();
}

GameReportScene::~GameReportScene()
{
	delete p_sb;
	delete p_reportDisplay;
	if (p_meta) delete p_meta;
}

void GameReportScene::Init()
{
	p_meta = new SongMetadata(m_mapName);
	p_reportDisplay->SetMetadata(p_meta);

	p_sb->SubmitSceneEntry();
	p_reportDisplay->SubmitSceneEntry();
}

void GameReportScene::End()
{
	p_sb->SubmitSceneExit();
	p_reportDisplay->SubmitSceneExit();
}