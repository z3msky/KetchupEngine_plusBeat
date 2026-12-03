#include "Paused.h"

#include "PauseMenu.h"

Paused::Paused(PauseMenu* menu)
	: PauseMode(menu)
{

}

void Paused::ProcessInput(AZUL_KEY k)
{
	switch (k)
	{
	case AZUL_KEY::KEY_ARROW_UP:
		p_menu->Prev();
		break;
	case AZUL_KEY::KEY_ARROW_DOWN:
		p_menu->Next();
		break;
	case AZUL_KEY::KEY_ENTER:
		p_menu->Choose();
		break;
	case AZUL_KEY::KEY_GRAVE_ACCENT:
		p_menu->Unpause();
		break;
	}
}

void Paused::DrawMenu()
{
	p_menu->DrawUI();
}