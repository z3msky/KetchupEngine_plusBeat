#include "EngineSettings.h"
#include "Ketchup.h"
#include "KetchupAttorney.h"

EngineSettings::EngineSettings()
	: p_ketchup(nullptr)
{

}

void EngineSettings::Attach(Ketchup* k)
{
	assert(!p_ketchup && "Game already attached to Setting");
	p_ketchup = k;
	Trace::out("Game->Setting attach\n");
}

void EngineSettings::SetWindowName(const char* pWindowName)
{
	assert(p_ketchup && "Game not attached to Setting");
	KetchupAttorney::Settings::SetWindowName(p_ketchup, pWindowName);
}

void EngineSettings::SetWidthHeight(const int width, const int height)
{
	assert(p_ketchup && "Game not attached to Setting");
	KetchupAttorney::Settings::SetWidthHeight(p_ketchup, width, height);
}

void EngineSettings::SetVsync(bool enable)
{
	assert(p_ketchup && "Game not attached to Setting");
	KetchupAttorney::Settings::SetVsync(p_ketchup, enable);
}

void EngineSettings::SetClearColor(float red, float green, float blue, float alpha)
{
	assert(p_ketchup && "Game not attached to Setting");
	p_ketchup->SetClearColor(red, green, blue, alpha);
}