#ifndef PlaythroughData_H
#define PlaythroughData_H

struct PlaythroughData
{
	float score = 0;
	float percentGrade = 0;
	std::string grade = "X";

	int maxCombo = 0;
	bool fullCombo = true;

	int numPerf = 0;
	int numGood = 0;
	int numBad = 0;
	int numMiss = 0;
};

#endif