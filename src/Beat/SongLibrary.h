#ifndef SongLibrary_H
#define SongLibrary_H

#include <list>
#include <map>

#include "UIWidget.h"

class KSprite;
class SelectorList;
class MetaDisplay;
class InputDelayAlarm;

class SongLibrary : public UIWidget, public GameObject
{
public:

	using SongName = std::string;

	SongLibrary();
	SongLibrary(UIWidget* parent);
	SongLibrary(const SongLibrary&) = delete;
	SongLibrary& operator = (const SongLibrary&) = delete;
	~SongLibrary();

	void Init();

	void EnterScene() override;
	void SubmitForInput();
	void ExitScene() override;
	void KeyPressed(AZUL_KEY k);

	void Draw2D() override;
	void UpdatePosScale() override;
	void DrawUI() override;

private:

	KSprite* p_frameDefault;
	SelectorList* p_songList;
	MetaDisplay* p_songData;
	InputDelayAlarm* p_inputDelay;
	
	void ReadSongData();

};

#endif
