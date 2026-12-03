#include "Ketchup.h"

#include <AzulCore.h>
#include <string>

#include "ShaderManager.h"
#include "ModelManager.h"

#include "ShaderManagerAttorney.h"
#include "EngineSettingsAttorney.h"
#include "EngineSettings.h"
#include "CameraManager.h"
#include "SceneManagerAttorney.h"
#include "TextureManagerAttorney.h"
#include "ModelManagerAttorney.h"
#include "FontManagerAttorney.h"
#include "ImageManagerAttorney.h"
#include "TerrainManagerAttorney.h"
#include "TimeManagerAttorney.h"
#include "SoundManagerAttorney.h"
#include "VisualizerAttorney.h"
#include "ScreenLogAttorney.h"
#include "ScreenScaleAttorney.h"


Ketchup* Ketchup::p_instance;

Ketchup::Ketchup()
	: p_settings(nullptr)
{

}

Ketchup::~Ketchup()
{
}

Ketchup* Ketchup::Instance()
{
	if (!p_instance) p_instance = new Ketchup();
	return p_instance;
}

void Ketchup::AttachSettings(EngineSettings* settings)
{
	Ketchup* ins = Instance();
	assert(!ins->p_settings && "Engine settings already set.");
	ins->p_settings = settings;
	Trace::out("Setting->Game attach\n");
	EngineSettingsAttorney::AttachGame::Attach(ins->p_settings, ins);
}

void Ketchup::Run()
{
	Trace::out("Ketchup::Run()\n");
	Instance()->run();
	Free();
}

void Ketchup::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void Ketchup::Initialize()
{
	Trace::out("Ketchup::Initialize()\n");
	assert(p_settings && "Engine settings must be set.");

	EngineSettingsAttorney::LoadInitEnd::InitGame(p_settings);
	ScreenScaleAttorney::Memory::Init();
}

void Ketchup::LoadContent()
{
	Trace::out("Ketchup::LoadContent()\n");
	assert(p_settings && "Engine settings must be set.");

	// Autoloads

	
	EngineSettingsAttorney::LoadInitEnd::LoadResources(p_settings);
}

void Ketchup::Update()
{
	TimeManagerAttorney::Time::UpdateTime();
	SceneManagerAttorney::UpdateDraw::UpdateCurrentScene();
}

void Ketchup::Draw()
{
	SceneManagerAttorney::UpdateDraw::DrawCurrentScene();
}

void Ketchup::UnLoadContent()
{
	Trace::out("Ketchup::UnLoadContent()\n");
	assert(p_settings && "Engine settings must be set.");

	EngineSettingsAttorney::LoadInitEnd::EndGame(Instance()->p_settings);

	// free assets
	ModelManagerAttorney::Memory::Free();
	TextureManagerAttorney::Memory::Free();
	ShaderManagerAttorney::Memory::Free();
	ImageManagerAttorney::Memory::Free();
	FontManagerAttorney::Memory::Free();
	TerrainManagerAttorney::Memory::Free();

	// free managers
	SceneManagerAttorney::Memory::Free();
	VisualizerAttorney::Memory::Free();
	TimeManagerAttorney::Memory::Free();
	SoundManagerAttorney::Memory::Free();

	// free tools
	ScreenLogAttorney::Memory::Free();
	ScreenScaleAttorney::Memory::Free();
}

void Ketchup::SetWindowName(const char* pWindowName)
{
	this->setWindowName(pWindowName);
}

void Ketchup::SetWidthHeight(const int width, const int height)
{
	this->setWidthHeight(width, height);
}

void Ketchup::SetVsync(bool enable)
{
	this->setVsync(enable);
}

int Ketchup::GetWidth()
{
	return Instance()->getWidth();
}

int Ketchup::GetHeight()
{
	return Instance()->getHeight();
}

float Ketchup::GetTimeInSeconds()
{
	return Instance()->Engine::GetTimeInSeconds();
}




