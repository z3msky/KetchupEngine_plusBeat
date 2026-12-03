#ifndef GoToTankGame_H
#define GoToTankGame_H

#include "SelectorListItem.h"

class TitleMenu;

class GoToTankGame : public SelectorListItem
{
public:

	GoToTankGame(TitleMenu* menu);
	GoToTankGame(const GoToTankGame&) = delete;
	GoToTankGame& operator = (const GoToTankGame&) = delete;
	~GoToTankGame();

	void OnSelect() override;
	void Execute() override;

private:

	TitleMenu* p_titleMenu;

};

#endif