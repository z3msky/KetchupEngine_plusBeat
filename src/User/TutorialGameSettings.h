#ifndef TutorialGameSettings_H
#define TutorialGameSettings_H

#include "EngineSettings.h"

class TutorialGameSettings: public EngineSettings
{
public:
	TutorialGameSettings() = default;
	TutorialGameSettings(const TutorialGameSettings&) = delete;
	TutorialGameSettings& operator = (const TutorialGameSettings&) = delete;
	~TutorialGameSettings() = default;

private:

	void LoadResources() override;
	void InitGame() override;
	void EndGame() override;

};

#endif 
