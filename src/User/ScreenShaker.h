#ifndef ScreenShaker_H
#define ScreenShaker_H

#include <AzulCore.h>
#include "GameObject.h"

// Based on GDC talk "Math for Game Programmers: Juicing Your Cameras With Math" 
// https://www.youtube.com/watch?v=tu-Qe66AvtY&t=985s

class ScreenShaker : public GameObject
{
public:

	const float m_shakeSpeed = 10;
	const unsigned int m_seed = 83430239;
	const float m_shakePower = 2;
	const float m_traumaDecay = 1;


	static ScreenShaker* Instance();
	static void Free();

	static void AddTrauma(float t);
	static Vect GetShake();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;

private:


	ScreenShaker();
	ScreenShaker(const ScreenShaker&) = delete;
	ScreenShaker& operator = (const ScreenShaker&) = delete;
	~ScreenShaker() = default;

	static ScreenShaker* p_instance;

	float m_trauma;

};

#endif