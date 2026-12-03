#ifndef GoToSongSelect_H
#define GoToSongSelect_H

#include "SelectorListItem.h"

class TitleMenu;

class GoToSongSelect : public SelectorListItem
{
public:

	GoToSongSelect(TitleMenu* menu);
	GoToSongSelect(const GoToSongSelect&) = delete;
	GoToSongSelect& operator = (const GoToSongSelect&) = delete;
	~GoToSongSelect();

	void OnSelect() override;
	void Execute() override;

private:

	TitleMenu* p_titleMenu;

};

#endif