/*

#ifndef BattleGameSettings_H
#define BattleGameSettings_H

#include "EngineSettings.h"

class BattleGameSettings : public EngineSettings
{
public:
	BattleGameSettings() = default;
	BattleGameSettings(const BattleGameSettings&) = delete;
	BattleGameSettings& operator = (const BattleGameSettings&) = delete;
	~BattleGameSettings() = default;

private:

	void LoadResources() override;
	void InitGame() override;
	void EndGame() override;

};

#endif

//*/
