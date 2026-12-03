#ifndef HUDElement_H
#define HUDElement_H

#include "GameObject.h"
#include "KSprite.h"

class UIElement : public GameObject
{
public:

	enum class ShowMode { SHOW, HIDE };

	UIElement();
	UIElement(const UIElement&) = delete;
	UIElement& operator = (const UIElement&) = delete;
	~UIElement() = default;

	void SetPos(float x, float y);
	void SetScale(float h, float w);

	void Show();
	void Hide();

protected:

	ShowMode m_showMode;

	float m_x = 50;
	float m_y = 500;
	float m_w = 200;
	float m_h = 50;

private:

	virtual void UpdatePos() {};
	virtual void UpdateScale() {};

};

#endif