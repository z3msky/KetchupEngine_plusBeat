#ifndef BotFlock_H
#define BotFlock_H

#include <AzulCore.h>

class Entity;
class Tank;
class FlockerBotTankController;

class BotFlock
{
public:

	BotFlock() = delete;
	BotFlock(const int botCount, Entity* target);
	BotFlock(const BotFlock&) = delete;
	BotFlock& operator = (const BotFlock&) = delete;
	~BotFlock();


private:

	const int m_botCount;

	void CalcMeanPos();
	void CalcMeanDir();

	Tank** m_tanks;
	FlockerBotTankController** m_controllers;

	Vect m_meanPos;
	Vect m_meanDir;

};

#endif