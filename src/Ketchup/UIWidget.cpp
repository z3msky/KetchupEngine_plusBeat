#include "UIWidget.h"

#include "SceneManager.h"
#include "Scene.h"
#include "UICanvas.h"

UIWidget::UIWidget()
	: m_parentX(0), m_parentY(0), m_parentH(0), m_parentW(0),
	  p_parent(nullptr)
{
	SetParent(SceneManager::GetCurrentScene()->GetCanvas());
}

UIWidget::UIWidget(UIWidget* parent)
	: m_parentX(0), m_parentY(0), m_parentH(0), m_parentW(0),
	p_parent(nullptr)
{
	SetParent(parent);
}

void UIWidget::SetParent(UIBase* parent)
{
	assert(parent);

	if (p_parent)
	{
		p_parent->RemoveChild(this);
	}

	p_parent = parent;
	p_parent->SetChild(this);

	UpdateParentValues();
}

void UIWidget::UpdateParentValues()
{
	m_parentX = p_parent->GetPixX();
	m_parentY = p_parent->GetPixY();
	m_parentW = p_parent->GetPixW();
	m_parentH = p_parent->GetPixH();

	UpdatePosScale();
}

void UIWidget::SetRelX(float x)
{
	m_relX = x;
	UpdatePosScale();
}

void UIWidget::SetRelY(float y)
{
	m_relY = y;
	UpdatePosScale();
}

void UIWidget::SetRelH(float h)
{
	m_relH = h;
	UpdatePosScale();
}

void UIWidget::SetRelW(float w)
{
	m_relW = w;
	UpdatePosScale();
}


float UIWidget::GetPixX()
{
	return m_parentX + (m_relX * m_parentW);
}

float UIWidget::GetPixY()
{
	return m_parentY + (m_relY * m_parentH);
}

float UIWidget::GetPixH()
{
	return m_parentH * m_relH;
}

float UIWidget::GetPixW()
{
	return m_parentW * m_relW;
}


