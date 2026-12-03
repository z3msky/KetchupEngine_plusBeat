#include "TimeManager.h"
#include "FreezeTime.h"
#include "KetchupAttorney.h"

TimeManager* TimeManager::p_instance;
FreezeTime* TimeManager::p_freezeTime;


TimeManager::TimeManager()
{
	p_freezeTime = new FreezeTime();

	m_currTime = 0;
	m_prevTime = 0;
	m_frameTime = 0;
}

TimeManager::~TimeManager()
{
	delete p_freezeTime;
}

TimeManager* TimeManager::Instance()
{
	if (!p_instance) p_instance = new TimeManager();
	return p_instance;
}

void TimeManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

float TimeManager::GetTime()
{
	return Instance()->m_currTime;
}

float TimeManager::UpdateTime()
{
	TimeManager* ins = Instance();
	ins->m_prevTime = ins->m_currTime;
	ins->m_currTime = ins->p_freezeTime->ComputeGameTime(ins->m_prevTime);
	ins->m_frameTime = ins->m_currTime - ins->m_prevTime;

	return ins->m_frameTime;
}

float TimeManager::GetFrameTime()
{
	return Instance()->m_frameTime;
}