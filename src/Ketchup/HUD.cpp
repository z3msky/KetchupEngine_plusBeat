#include "HUD.h"

#include "Ketchup.h"
#include "Gauge.h"

HUD* HUD::p_instance;

HUD::HUD()
{
	p_healthBar = new Gauge();
	p_healthBar->SetPos(25, 75);
	p_healthBar->SetScale(50, 300);
}

HUD::~HUD()
{
	delete p_healthBar;
}

HUD* HUD::Instance()
{
	if (!p_instance) p_instance = new HUD();
	return p_instance;
}

void HUD::AllEnterScene()
{
	Instance()->p_healthBar->SubmitSceneEntry();
}

void HUD::AllExitScene()
{
	Instance()->p_healthBar->SubmitSceneExit();
}

void HUD::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void HUD::UpdateHealthBar(int health, int max)
{
	HUD* ins = Instance();
	ins->p_healthBar->SetValue(health, max);
}