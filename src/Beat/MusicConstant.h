#ifndef MusicConstant_H
#define MusicConstant_H

static struct
{
	// chart constants
	float holdNoteThreshold = 0.25f;

	// gameplay constants
	float noteSpeed = 30;
	float foresight = 3.0f;
	
	// base note values
	float minNoteValue = 5;
	float maxNoteValue = 10;

	// combo multiplier
	float maxComboBonus = 0.3f;

	// note score thresholds
	float perfect = 0.04f;
	float good = 0.08f;
	float bad = 0.16f;

	// grade thresholds
	float gradeF = 0.5f;
	float gradeD = 0.6f;
	float gradeC = 0.7f;
	float gradeB = 0.8f;
	float gradeA = 0.9f;
	float gradeS = 0.95f;
	float gradeSS = 1.00f;
	float gradeSSS = 1.05f;

} MusicConfig;

#endif
