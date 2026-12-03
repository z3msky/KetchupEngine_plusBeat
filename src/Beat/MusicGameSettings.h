#ifndef MusicGameSettings_H
#define MusicGameSettings_H

#include "EngineSettings.h"

class MusicGameSettings: public EngineSettings
{
public:
	MusicGameSettings() = default;
	MusicGameSettings(const MusicGameSettings&) = delete;
	MusicGameSettings& operator = (const MusicGameSettings&) = delete;
	~MusicGameSettings() = default;

private:

	void LoadResources() override;
	void InitGame() override;
	void EndGame() override;

};

#endif 
