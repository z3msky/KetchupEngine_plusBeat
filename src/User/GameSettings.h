#ifndef GameSettings_H
#define GameSettings_H

#include "EngineSettings.h"

class GameSettings : public EngineSettings
{
public:
	GameSettings() = default;
	GameSettings(const GameSettings&) = delete;
	GameSettings& operator = (const GameSettings&) = delete;
	~GameSettings() = default;

private:

	void LoadResources() override;
	void InitGame() override;
	void EndGame() override;

};

#endif 
