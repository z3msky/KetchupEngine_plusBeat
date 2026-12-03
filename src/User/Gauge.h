#ifndef Gauge_H
#define Gauge_H

#include "UIElement.h"

class KSprite;
class SpriteString;

class Gauge : public UIElement
{
public:

	const float m_flairSpeed = 5;

	Gauge();
	Gauge(const Gauge&) = delete;
	Gauge& operator = (const Gauge&) = delete;
	~Gauge();

	void SetValue(int val, int max);

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw2D() override;

private:

	void UpdatePos() override;
	void UpdateScale() override;

	float m_val;
	float m_flairVal;
	float m_modMax;

	float m_yellowThresh = 0.5;
	float m_greenThresh = 0.25;

	KSprite* p_frameDefault;
	KSprite* p_trueBar;
	KSprite* p_flairBar;
	SpriteString* p_readOut;

};

#endif