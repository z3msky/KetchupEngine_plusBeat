#ifndef SoundManager_H
#define SoundManager_H

#include <irrKlang.h>
#include <string>

class SoundManager
{
public:

	static irrklang::ISound* Load(std::string path);
	static irrklang::ISound* Play(std::string path, bool loop = false, bool startPaused = false);
	static void Stop(irrklang::ISound* sound);

private:

	irrklang::ISoundEngine* p_engine;

	static SoundManager* p_instance;
	static SoundManager* Instance();
	static void Free();

	SoundManager();
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator = (const SoundManager&) = delete;
	~SoundManager();

	friend class SoundManagerAttorney;

};

#endif
