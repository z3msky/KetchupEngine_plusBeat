#ifndef Paused_H
#define Paused_H

#include "PauseMode.h"

class Paused : public PauseMode
{
public:

	Paused() = delete;
	Paused(PauseMenu* menu);
	Paused(const Paused&) = delete;
	Paused& operator = (const Paused&) = delete;
	~Paused() = default;

	void ProcessInput(AZUL_KEY k) override;
	void DrawMenu() override;

};

#endif
