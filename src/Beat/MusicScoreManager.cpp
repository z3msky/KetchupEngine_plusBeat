#include "MusicScoreManager.h"

#include <cmath>

#include "MusicConstant.h"
#include "Note.h"
#include "Lane.h"
#include "FontManager.h"
#include "SceneManager.h"
#include "SpriteString.h"
#include "ReportScene.h"

MusicScoreManager::MusicScoreManager(ReportScene* report, std::string songTitle)
	: m_combo(0), totalNotes(0), p_reportScene(report), m_mapName(songTitle)
{
	p_noteGradeString = new SpriteString("grade", FontManager::Get("Myanmar30"));
	p_noteGradeString->SetPos(1000, 600);

	p_comboString = new SpriteString("combo", FontManager::Get("Myanmar30"));
	p_comboString->SetPos(1000, 550);

	p_scoreString = new SpriteString("score", FontManager::Get("Myanmar30"));
	p_scoreString->SetPos(1000, 300);

	m_reportSent = false;
}

MusicScoreManager::~MusicScoreManager()
{
	delete p_noteGradeString;
	delete p_comboString;
	delete p_scoreString;
	if (!m_reportSent) delete p_reportScene;
}

void MusicScoreManager::EnterScene()
{
	Drawable::SubmitRegistration();
	m_reportSent = false;
}

void MusicScoreManager::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void MusicScoreManager::Draw2D()
{
	p_noteGradeString->Render();
	p_comboString->Render();
	p_scoreString->Render();
}

void MusicScoreManager::ScoreNote(float error)
{
	std::string noteGrade;
	float absError = std::fabsf(error);

	totalNotes++;

	Trace::out("%f - ", absError);

	// Update combo and stats
	bool missed = false;
	if (absError <= MusicConfig.perfect)
	{
		noteGrade = "Perfect!";
		AddCombo(1);
		m_data.numPerf++;
	}
	else if (absError <= MusicConfig.good)
	{
		noteGrade = "Good!";
		AddCombo(1);
		m_data.numGood++;
	}
	else if (absError <= MusicConfig.bad)
	{
		noteGrade = "Bad...";
		BreakCombo();
		m_data.numBad++;
	}
	else {
		// Miss
		noteGrade = "Miss...";
		missed = true;
		BreakCombo();
		m_data.numMiss++;
	}

	Trace::out((noteGrade + "\n").c_str());

	// Add Score
	float scorePercent = (MusicConfig.bad - absError) / MusicConfig.bad;
	float noteScore;
	if (missed)
	{
		noteScore = 0;
	}
	else
	{
		noteScore = scorePercent * (MusicConfig.maxNoteValue - MusicConfig.minNoteValue) + MusicConfig.minNoteValue;
		Trace::out("\tBase Score: %f\n", noteScore);
		float comboBonusScore = noteScore * ComboBonus();
		Trace::out("\tCombo Bonus: %f\n", comboBonusScore);
		noteScore += comboBonusScore;
	}

	m_data.score += noteScore;

	Trace::out("\tAdded Score: %f\n", noteScore);
	Trace::out("\tScore: %f\n", m_data.score);
	Trace::out("\tCombo: %d\n", m_combo);

	std::string scoreStr = "";
	scoreStr += std::to_string(m_data.score) + "\n";
	scoreStr += "Perfect: " + std::to_string(m_data.numPerf) + "\n";
	scoreStr += "Good: " + std::to_string(m_data.numGood) + "\n";
	scoreStr += "Bad: " + std::to_string(m_data.numBad) + "\n";
	scoreStr += "Miss: " + std::to_string(m_data.numMiss) + "\n";

	p_noteGradeString->SetText(noteGrade);
	p_comboString->SetText(std::to_string(m_combo) + " Combo!");
	p_scoreString->SetText(scoreStr);

}

void MusicScoreManager::AddCombo(int n)
{
	m_combo += n;
	if (m_combo > m_data.maxCombo) m_data.maxCombo = m_combo;
}

void MusicScoreManager::BreakCombo()
{
	m_combo = 0;
	m_data.fullCombo = false;
}

float MusicScoreManager::ComboBonus()
{
	float currCombo = (float)m_combo;
	float bonusPercent = currCombo / totalNotes;

	return bonusPercent * MusicConfig.maxComboBonus;
}

void MusicScoreManager::GoToReport()
{
	GradePlaythrough();

	// So we don't delete the report scene
	m_reportSent = true;
	p_reportScene->SetPlaythroughData(m_data, m_mapName);
	SceneManager::SetNextScene(p_reportScene);


	//Trace::out("|------- Score Report --------\n");
	//if (m_data.fullCombo) Trace::out("| Full Combo!\n");
	//Trace::out("| Score:     %f\n", m_data.score);
	//Trace::out(("| Grade:     " + m_data.grade + "\n").c_str());
	//Trace::out("| Max Combo: %d\n", m_data.maxCombo);
	//Trace::out("| Perf:      %d\n", m_data.numPerf);
	//Trace::out("| Good:      %d\n", m_data.numGood);
	//Trace::out("| Bad:       %d\n", m_data.numBad);
	//Trace::out("| Miss:      %d\n", m_data.numMiss);
	//Trace::out("|-----------------------------\n");
}

void MusicScoreManager::GradePlaythrough()
{
	float perfectScore = totalNotes * MusicConfig.maxNoteValue;
	m_data.percentGrade = m_data.score / perfectScore;

	if (m_data.percentGrade >= MusicConfig.gradeSSS) m_data.grade = "SSS";
	else if (m_data.percentGrade >= MusicConfig.gradeSS) m_data.grade = "SS";
	else if (m_data.percentGrade >= MusicConfig.gradeS) m_data.grade = "S";
	else if (m_data.percentGrade >= MusicConfig.gradeA) m_data.grade = "A";
	else if (m_data.percentGrade >= MusicConfig.gradeB) m_data.grade = "B";
	else if (m_data.percentGrade >= MusicConfig.gradeC) m_data.grade = "C";
	else if (m_data.percentGrade >= MusicConfig.gradeD) m_data.grade = "D";
	else m_data.grade = "F";
}