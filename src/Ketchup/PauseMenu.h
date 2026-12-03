#ifndef PauseMenu_H
#define PauseMenu_H

#include <list>
#include <map>

#include "UIWidget.h"

class KSprite;
class SelectorList;
class PauseMode;
class Paused;
class Unpaused;
class SongPlayer;

class PauseMenu : public UIWidget, public GameObject
{
public:

	PauseMenu(SongPlayer* player, std::string songName);
	PauseMenu(UIWidget* parent, SongPlayer* player, std::string songName);
	PauseMenu(const PauseMenu&) = delete;
	PauseMenu& operator = (const PauseMenu&) = delete;
	~PauseMenu();

	void Init(std::string songName);

	void EnterScene() override;
	void ExitScene() override;
	void KeyPressed(AZUL_KEY k);

	void Draw2D() override;
	void UpdatePosScale() override;
	void DrawUI() override;

	void Pause();
	void Unpause();

	void Next();
	void Prev();
	void Choose();

private:

	std::string m_restartSong;

	KSprite* p_frameDefault;
	SelectorList* p_options;

	PauseMode* p_currMode;
	Paused* p_paused;
	Unpaused* p_unpaused;

	SongPlayer* p_player;

};

#endif
