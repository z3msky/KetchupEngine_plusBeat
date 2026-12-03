#ifndef TextDisplay_H
#define TextDisplay_H

#include <list>
#include <string>

#include "UIWidget.h"

class SpriteString;

class GoBackSign : public UIWidget, public GameObject
{
public:

	GoBackSign(std::string targetSceneName, std::string fontKey);
	GoBackSign(UIWidget* parent, std::string targetSceneName, std::string fontKey);
	GoBackSign(const GoBackSign&) = delete;
	GoBackSign& operator = (const GoBackSign&) = delete;
	~GoBackSign();

	void SetText(std::string text);
	void SetTextBeforeMessage(std::string text);

	void EnterScene() override;
	void ExitScene() override;

	void UpdatePosScale() override;
	void Draw() override;
	void DrawUI() override;


private:

	std::string m_text;
	SpriteString* p_textDisplay;

	void Init(std::string fontKey);
};

#endif