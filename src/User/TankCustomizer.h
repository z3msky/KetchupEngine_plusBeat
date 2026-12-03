#ifndef TankCustomizer_H
#define TankCustomizer_H

#include <AzulCore.h>
#include <string>

#include "Tank.h"
#include "UIElement.h"

class KSprite;
class SpriteString;

class TankCustomizer : public UIElement
{
public:

	TankCustomizer(Tank* tank);
	TankCustomizer(const TankCustomizer&) = delete;
	TankCustomizer& operator = (const TankCustomizer&) = delete;
	~TankCustomizer();

	void EnterScene() override;
	void ExitScene() override;

	void Draw2D() override;

	void UpdateStats();
	std::string GenerateSpecString(const TankSpec& spec);
	


private:

	int m_specIndex;
	Tank* p_tank;
	KSprite* p_frameDefault;
	SpriteString* p_specText;

	void UpdatePos() override;
	void UpdateScale() override;

};

#endif