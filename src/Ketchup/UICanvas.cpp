#include "UICanvas.h"

#include "Ketchup.h"

UICanvas::UICanvas()
	: m_pixH(0), m_pixW(0)
{
	AdjustToWindowSize();
}

void UICanvas::AdjustToWindowSize()
{
	m_pixH = (float)Ketchup::GetHeight();
	m_pixW = (float)Ketchup::GetWidth();
}

float UICanvas::GetPixX()
{
	return 0;
}

float UICanvas::GetPixY()
{
	return 0;
}

float UICanvas::GetPixW()
{
	return m_pixW;
}

float UICanvas::GetPixH()
{
	return m_pixH;
}
