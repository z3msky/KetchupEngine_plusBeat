#include "Unpaused.h"

#include "PauseMenu.h"

Unpaused::Unpaused(PauseMenu* menu)
	: PauseMode(menu)
{

}

void Unpaused::ProcessInput(AZUL_KEY k)
{
	if (k == AZUL_KEY::KEY_GRAVE_ACCENT)
		p_menu->Pause();
}