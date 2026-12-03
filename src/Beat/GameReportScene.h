#ifndef GameReportScene_H
#define GameReportScene_H

#include "ReportScene.h"

class Skybox;
class ScoreReport;
class SongMetadata;

class GameReportScene : public ReportScene
{
public:

	GameReportScene();
	GameReportScene(const GameReportScene&) = delete;
	GameReportScene& operator = (const GameReportScene&) = delete;
	~GameReportScene();

private:

	virtual void Init() override;
	virtual void End() override;

	Skybox* p_sb;
	ScoreReport* p_reportDisplay;
	SongMetadata* p_meta;

};

#endif
