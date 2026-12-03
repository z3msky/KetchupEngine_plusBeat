#include "BotFlock.h"
#include "Tank.h"
#include "FlockerBotTankController.h"

BotFlock::BotFlock(const int botCount, Entity* target)
	: m_botCount(botCount)
{
	m_tanks = new Tank*[m_botCount];
	m_controllers = new FlockerBotTankController*[m_botCount];
	
	for (int i = 0; i < m_botCount; i++)
	{
		m_tanks[i] = new Tank();
		Matrix rot = Matrix(RotAxisAngleType::ROT_AXIS_ANGLE, Vect(0, 1, 0), 0.5f * (float)i);
		Matrix trans = Matrix(TRANS, 100 * i - (50 * (float)m_botCount), 0, 50);
		Matrix rotTrans = rot * trans;
		m_tanks[i]->GetTransform().SetRotTrans(rotTrans);
		m_controllers[i] = new FlockerBotTankController(target);
		m_tanks[i]->AttachController(m_controllers[i]);
	}

	target;
}

BotFlock::~BotFlock()
{
	for (int i = 0; i < m_botCount; i++)
	{
		delete m_tanks[i];
		delete m_controllers[i];
	}

	delete[] m_tanks;
	delete[] m_controllers;
}

void BotFlock::CalcMeanPos()
{
	m_meanPos = Vect(0, 0, 0);
	Vect tankPos;

	for (int i = 0; i < m_botCount; i++)
	{
		tankPos = m_tanks[i]->GetTransform().GetPos();
		m_meanPos += tankPos;
	}

	m_meanPos = m_meanPos * (1.0f / (float)m_botCount);
}

void BotFlock::CalcMeanDir()
{
	m_meanDir = Vect(0, 0, 0);
	Vect tankDir;

	for (int i = 0; i < m_botCount; i++)
	{
		tankDir = m_tanks[i]->GetTransform().GetFwdVect();
		m_meanDir += tankDir;
	}

	m_meanDir = m_meanDir * (1.0f / (float)m_botCount);
}