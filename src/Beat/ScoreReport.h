#ifndef ScoreReport_H
#define ScoreReport_H

#include "UIWidget.h"

class KSprite;
class SpriteString;
class SongMetadata;
class MetaDisplay;

class ScoreReport : public UIWidget, public GameObject
{
public:

	using SongName = std::string;

	ScoreReport();
	ScoreReport(UIWidget* parent);
	ScoreReport(const ScoreReport&) = delete;
	ScoreReport& operator = (const ScoreReport&) = delete;
	~ScoreReport();

	void Init();
	void SetMetadata(SongMetadata* meta);

	void EnterScene() override;
	void ExitScene() override;
	void KeyPressed(AZUL_KEY k);

	void Draw2D() override;
	void UpdatePosScale() override;
	void DrawUI() override;

private:

	KSprite* p_frameDefault;
	SpriteString* p_continueText;
	MetaDisplay* p_metaDisplay;
	SongMetadata* p_meta;

};

#endif
