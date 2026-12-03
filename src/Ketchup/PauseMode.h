#ifndef PauseMode_H
#define PauseMode_H

#include <AzulCore.h>

class PauseMenu;

class PauseMode
{
public:

	PauseMode() = delete;
	PauseMode(PauseMenu* menu) : p_menu(menu) { menu; };
	PauseMode(const PauseMode&) = delete;
	PauseMode& operator = (const PauseMode&) = delete;
	virtual ~PauseMode() = default;

	virtual void ProcessInput(AZUL_KEY k) = 0;
	virtual void DrawMenu() {};

protected:

	PauseMenu* p_menu;

};

#endif
