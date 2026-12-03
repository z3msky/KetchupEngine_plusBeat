#ifndef RhythmScoreManager_H
#define RhythmScoreManager_H

#include <string>
#include "GameObject.h"
#include "PlaythroughData.h"

class SpriteString;
class ReportScene;

class MusicScoreManager : public GameObject
{
public:

	MusicScoreManager() = delete;
	MusicScoreManager(ReportScene* report, std::string songTitle);
	MusicScoreManager(const MusicScoreManager&) = delete;
	MusicScoreManager& operator = (const MusicScoreManager&) = delete;
	~MusicScoreManager();

	void EnterScene() override;
	void ExitScene() override;
	
	void Draw2D() override;

	void ScoreNote(float error);
	void GoToReport();

private:

	std::string m_mapName;
	float totalNotes;
	bool m_reportSent;

	void AddCombo(int n);
	void BreakCombo();
	float ComboBonus();
	void GradePlaythrough();

	int m_combo;
	PlaythroughData m_data;

	SpriteString* p_noteGradeString;
	SpriteString* p_comboString;
	SpriteString* p_scoreString;

	ReportScene* p_reportScene;

};

#endif