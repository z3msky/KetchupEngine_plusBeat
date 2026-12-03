#ifndef TitleMenu_H
#define TitleMenu_H

#include "UIWidget.h"

class KSprite;
class SelectorList;
class SpriteDisplay;
class GoToSongSelect;
class GoToTankGame;
class GoToControls;

class TitleMenu : public UIWidget, public GameObject
{
public:
	TitleMenu();
	TitleMenu(UIWidget* parent);
	TitleMenu(const TitleMenu&) = delete;
	TitleMenu& operator = (const TitleMenu&) = delete;
	~TitleMenu();

	void Init();

	void EnterScene() override;
	void ExitScene() override;
	void KeyPressed(AZUL_KEY k);

	void Draw2D() override;
	void UpdatePosScale() override;
	void DrawUI() override;

	void SetLogoBeat();
	void SetLogoTank();

private:

	KSprite* p_frameDefault;
	KSprite* p_beatLogo;
	KSprite* p_tankLogo;
	SpriteDisplay* p_logo;

	SelectorList* p_menuList;
	GoToSongSelect* p_toSongs;
	GoToTankGame* p_toTank;
	GoToControls* p_toControls;
};

#endif
