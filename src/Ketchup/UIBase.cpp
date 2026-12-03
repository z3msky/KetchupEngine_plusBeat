#include "UIBase.h"

UIBase::UIBase()
	: m_relX(0), m_relY(0), m_relH(0), m_relW(0)
{

}

void UIBase::SendPosToChildren()
{
	for each (UIBase * widget in m_children)
	{
		widget->UpdateParentValues();
	}
}

void UIBase::SetChild(UIBase* child)
{
	m_children.push_back(child);
}

void UIBase::RemoveChild(UIBase* child)
{
	m_children.remove(child);
}

void UIBase::DrawChildren()
{
	for each (UIBase * widget in m_children)
	{
		widget->DrawUI();
	}
}