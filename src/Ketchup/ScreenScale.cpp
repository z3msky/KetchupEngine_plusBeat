#include "ScreenScale.h"
#include "Ketchup.h"

ScreenScale* ScreenScale::p_instance;


ScreenScale::ScreenScale()
	: m_origScreenW(1), m_origScreenH(1)
{
}

ScreenScale::~ScreenScale()
{
}

ScreenScale* ScreenScale::Instance()
{
	if (!p_instance) p_instance = new ScreenScale();
	return p_instance;
}

void ScreenScale::Init()
{
	ScreenScale* ins = Instance();
	ins->m_origScreenW = (float)Ketchup::GetWidth();
	ins->m_origScreenH = (float)Ketchup::GetHeight();
}

void ScreenScale::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

float ScreenScale::GetOrigH()
{
	ScreenScale* ins = Instance();
	return ins->m_origScreenH;
}

float ScreenScale::GetOrigW()
{
	ScreenScale* ins = Instance();
	return ins->m_origScreenW;
}

void ScreenScale::ScaleMousePos(float& x, float& y)
{
	ScreenScale* ins = Instance();

	float wRat = (float)Ketchup::GetWidth() /  ins->m_origScreenW;
	float hRat = (float)Ketchup::GetHeight() / ins->m_origScreenH;

	x /= wRat;
	y /= hRat;
}