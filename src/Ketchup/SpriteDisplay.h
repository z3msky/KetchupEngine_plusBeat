#ifndef SpriteDisplay_H
#define SpriteDisplay_H

#include <list>
#include <string>

#include "UIWidget.h"

class KSprite;
class SpriteString;

class SpriteDisplay : public UIWidget
{
public:

	SpriteDisplay();
	SpriteDisplay(UIWidget* parent);
	SpriteDisplay(const SpriteDisplay&) = delete;
	SpriteDisplay& operator = (const SpriteDisplay&) = delete;
	~SpriteDisplay();

	void SetSprite(KSprite* sprite);
	void RemoveSprite();

	void UpdatePosScale() override;
	void DrawUI() override;


private:

	KSprite* p_placeholder;
	KSprite* p_sprite;

	void Init();
};

#endif