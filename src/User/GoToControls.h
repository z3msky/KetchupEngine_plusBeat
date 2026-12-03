#ifndef GoToControls_H
#define GoToControls_H

#include "SelectorListItem.h"

class TitleMenu;

class GoToControls : public SelectorListItem
{
public:

	GoToControls(TitleMenu* menu);
	GoToControls(const GoToControls&) = delete;
	GoToControls& operator = (const GoToControls&) = delete;
	~GoToControls();

	void OnSelect() override;
	void Execute() override;

private:

	TitleMenu* p_titleMenu;

};

#endif