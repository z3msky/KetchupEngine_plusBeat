#ifndef HUD_H
#define HUD_H

#include <AzulCore.h>
#include <map>

#include "Gauge.h"

class Gauge;
class Tank;

class HUD
{
public:

	using EntityGaugeMap = std::map<Tank*, Gauge*>;

	static void AllEnterScene();
	static void AllExitScene();
	static void Free();
	static void UpdateHealthBar(int health, int max);

private:

	static HUD* Instance();

	HUD();
	HUD(const HUD&) = delete;
	HUD& operator= (const HUD&) = delete;
	~HUD();

	Gauge* p_healthBar;
	EntityGaugeMap m_entityGauges;

	static HUD* p_instance;
};

#endif