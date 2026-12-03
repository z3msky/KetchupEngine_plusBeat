#include "SoundManager.h"

SoundManager* SoundManager::p_instance;

irrklang::ISound* SoundManager::Load(std::string path)
{
	return Play(path, false, true);
}

irrklang::ISound* SoundManager::Play(std::string path, bool loop, bool startPaused)
{
	return Instance()->p_engine->play2D(path.c_str(), loop, startPaused);
}

void SoundManager::Stop(irrklang::ISound* sound)
{
	sound->stop();
}

SoundManager* SoundManager::Instance()
{
	if (!p_instance) p_instance = new SoundManager();
	return p_instance;
}

SoundManager::SoundManager()
{
	p_engine = irrklang::createIrrKlangDevice();
	p_engine->setSoundVolume(1);
}

void SoundManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

SoundManager::~SoundManager()
{
	p_engine->drop();
}

