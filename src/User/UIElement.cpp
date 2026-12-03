#include "UIElement.h"

UIElement::UIElement()
	: m_showMode(ShowMode::HIDE)
{

}

void UIElement::Show()
{
	if (m_showMode == ShowMode::HIDE)
	{
		Drawable::SubmitRegistration();
		m_showMode = ShowMode::SHOW;
	}
}

void UIElement::Hide()
{
	if (m_showMode == ShowMode::SHOW)
	{
		Drawable::SubmitDeregistration();
		m_showMode = ShowMode::HIDE;
	}
}

void UIElement::SetPos(float x, float y)
{
	m_x = x;
	m_y = y;
	UpdatePos();
}

void UIElement::SetScale(float h, float w)
{
	m_h = h;
	m_w = w;
	UpdateScale();
}