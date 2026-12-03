#include "ScreenShaker.h"

#include "TimeManager.h"
#include "KMath.h"

ScreenShaker* ScreenShaker::p_instance;

ScreenShaker::ScreenShaker()
	: m_trauma(0)
{
}

ScreenShaker* ScreenShaker::Instance()
{
	if (!p_instance) p_instance = new ScreenShaker();
	return p_instance;
}

void ScreenShaker::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void ScreenShaker::EnterScene()
{
	Updatable::SubmitRegistration();
}

void ScreenShaker::ExitScene()
{
	Updatable::SubmitDeregistration();
}


void ScreenShaker::Update()
{
	ScreenShaker* ins = Instance();
	ins->m_trauma -= m_traumaDecay * TimeManager::GetFrameTime();
	if (ins->m_trauma < 0) ins->m_trauma = 0;
}

void ScreenShaker::AddTrauma(float t)
{
	ScreenShaker* ins = Instance();
	ins->m_trauma += t;
	if (ins->m_trauma > 1) ins->m_trauma = 1;
}

Vect ScreenShaker::GetShake()
{
	ScreenShaker* ins = Instance();

	float t = TimeManager::GetTime() * ins->m_shakeSpeed;

	float shakeAmt = std::powf(ins->m_trauma, ins->m_shakePower);

	float x = shakeAmt * KMath::CubicPerlin1D(ins->m_seed, 16, t);
	float y = shakeAmt * KMath::CubicPerlin1D(ins->m_seed + 1, 16, t);
	float z = shakeAmt * KMath::CubicPerlin1D(ins->m_seed + 2, 16, t);

	return Vect(x, y, z);
}