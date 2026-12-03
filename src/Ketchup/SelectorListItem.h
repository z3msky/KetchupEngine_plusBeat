#ifndef SelectorListItem_H
#define SelectorListItem_H

#include <list>
#include <string>

#include "UIWidget.h"

class KSprite;
class SpriteString;

class SelectorListItem : public UIWidget
{
public:

	SelectorListItem();
	SelectorListItem(std::string text);
	SelectorListItem(const SelectorListItem&) = delete;
	SelectorListItem& operator = (const SelectorListItem&) = delete;
	virtual ~SelectorListItem();

	void SetText(std::string text);
	void SetSelected(bool sel);

	virtual void OnSelect() {};
	virtual void OnDeselect() {};
	virtual void Execute();

	void UpdatePosScale() override;
	void DrawUI() override;

protected:

	std::string m_text;

private:

	bool m_selected;

	KSprite* p_frameDefault;
	KSprite* p_frameSelected;
	KSprite* p_frameCurrent;
	SpriteString* p_textDisplay;

	void Init();
};

#endif