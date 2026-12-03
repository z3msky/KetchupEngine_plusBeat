#ifndef Unpaused_H
#define Unpaused_H

#include "PauseMode.h"

class Unpaused : public PauseMode
{
public:

	Unpaused() = delete;
	Unpaused(PauseMenu* menu);
	Unpaused(const Unpaused&) = delete;
	Unpaused& operator = (const Unpaused&) = delete;
	~Unpaused() = default;

	void ProcessInput(AZUL_KEY k) override;

};

#endif
