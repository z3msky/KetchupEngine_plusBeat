#ifndef SelectorList_H
#define SelectorList_H

#include <list>

#include "UIWidget.h"

class KSprite;
class SelectorListItem;

class SelectorList : public UIWidget
{
public:

	using ItemList = std::list<SelectorListItem*>;
	using ItemRef = ItemList::iterator;

	SelectorList();
	SelectorList(UIWidget* parent);
	SelectorList(const SelectorList&) = delete;
	SelectorList& operator = (const SelectorList&) = delete;
	~SelectorList();

	void AddItem(SelectorListItem* item);
	SelectorListItem* SelectedItem();

	void Next();
	void Prev();
	void Choose();

	void ArrangeItems();
	void UpdatePosScale() override;
	void DrawUI() override;

private:

	KSprite* p_frameDefault;
	ItemList m_items;
	ItemRef p_selected;

	int m_shownItemCount;

	void Init();
	void DeselectAll();

};

#endif