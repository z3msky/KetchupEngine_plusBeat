#ifndef MetaDisplay_H
#define MetaDisplay_H

#include <list>
#include <string>

#include "UIWidget.h"

class SongMetadata;
class KSprite;
class SpriteString;
class SpriteDisplay;

class MetaDisplay : public UIWidget
{
public:

	MetaDisplay();
	MetaDisplay(UIWidget* parent);
	MetaDisplay(const MetaDisplay&) = delete;
	MetaDisplay& operator = (const MetaDisplay&) = delete;
	virtual ~MetaDisplay();

	void SetSong(SongMetadata* meta);

	void UpdatePosScale() override;
	void DrawUI() override;

private:

	bool m_selected;

	KSprite* p_frameDefault;
	SpriteString* p_info;
	SpriteDisplay* p_cover;

	void Init();
};

#endif