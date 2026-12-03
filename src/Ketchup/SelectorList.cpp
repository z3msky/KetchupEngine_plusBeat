#include "SelectorList.h"

#include "SelectorListItem.h"
#include "KSprite.h"

SelectorList::SelectorList()
{
	Init();
}

SelectorList::SelectorList(UIWidget* parent)
	: UIWidget(parent)
{
	Init();
}

void SelectorList::Init()
{
	m_shownItemCount = 5;
	p_frameDefault = new KSprite("framebg60");

	SetRelX(0.05f);
	SetRelY(0.05f);
	SetRelH(0.9f);
	SetRelW(0.9f);
}

SelectorList::~SelectorList()
{
	delete p_frameDefault;

	for each (SelectorListItem * item in m_items)
	{
		delete item;
	}
}

void SelectorList::AddItem(SelectorListItem* item)
{
	item->SetParent(this);
	m_items.push_back(item);

	DeselectAll();
	p_selected = m_items.begin();
	SelectedItem()->SetSelected(true);
	ArrangeItems();
}

SelectorListItem* SelectorList::SelectedItem()
{
	if (m_items.size() == 0) return nullptr;
	return *p_selected;
}

void SelectorList::Next()
{
	if (m_items.size() < 1) return;
	DeselectAll();

	// Get next item
	p_selected++;
	if (p_selected == m_items.end())
	{
		p_selected = m_items.begin();
	}

	// Select new
	SelectedItem()->SetSelected(true);
	ArrangeItems();
}

void SelectorList::Prev()
{
	if (m_items.size() < 1) return;
	DeselectAll();

	// Get next item
	if (p_selected == m_items.begin())
	{
		p_selected = m_items.end();
	}
	p_selected--;

	// Select new
	SelectedItem()->SetSelected(true);
	ArrangeItems();
}
void SelectorList::Choose()
{
	if (m_items.size() < 1) return;
	SelectedItem()->Execute();
}

void SelectorList::DeselectAll()
{
	for each (SelectorListItem * item in m_items)
	{
		item->SetSelected(false);
	}
}

void SelectorList::ArrangeItems()
{
	float spaceForItem = (1.0f) / (float)(m_shownItemCount + 1);
	float margin = spaceForItem / m_shownItemCount;
	float currRelY = 1.0f - spaceForItem - margin;

	int n = 0;
	for each (SelectorListItem * item in m_items)
	{
		if (n < m_shownItemCount)
		{
			item->SetRelX(0.025f);
			item->SetRelY(currRelY);
			item->SetRelW(0.95f);
			item->SetRelH(spaceForItem);

			currRelY -= (spaceForItem + margin);
			n++;
		}
	}
}

void SelectorList::UpdatePosScale()
{
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(GetPixX(), GetPixY());
	p_frameDefault->SetPixWidth(GetPixW());
	p_frameDefault->SetPixHeight(GetPixH());

	ArrangeItems();

	SendPosToChildren();
}

void SelectorList::DrawUI()
{
	p_frameDefault->Render();

	DrawChildren();
}
