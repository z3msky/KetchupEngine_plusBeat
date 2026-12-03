#include "ReportScene.h"

ReportScene::~ReportScene()
{

}

void ReportScene::SetPlaythroughData(PlaythroughData data, std::string mapName)
{
	m_data = data;
	m_mapName = mapName;
}