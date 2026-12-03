#include "GoBackSign.h"

#include "SpriteString.h"

GoBackSign::GoBackSign(std::string targetSceneName, std::string fontKey)
	: m_text("Press tilde (~) to return to " + targetSceneName)
{
	Init(fontKey);
}

GoBackSign::GoBackSign(UIWidget* parent, std::string targetSceneName, std::string fontKey)
	: UIWidget(parent), m_text("Press tilde (~) to return to " + targetSceneName)
{
	Init(fontKey);
}

void GoBackSign::Init(std::string fontKey)
{
	p_textDisplay = new SpriteString(m_text, fontKey);
}

GoBackSign::~GoBackSign()
{
	delete p_textDisplay;
}

void GoBackSign::SetText(std::string text)
{
	m_text = text;
	p_textDisplay->SetText(m_text);
}

void GoBackSign::SetTextBeforeMessage(std::string text)
{
	std::string str = text + m_text;
	p_textDisplay->SetText(str);
}

void GoBackSign::UpdatePosScale()
{
	p_textDisplay->SetPos(GetPixX(), GetPixY());

	SendPosToChildren();
}

void GoBackSign::EnterScene()
{
	Drawable::SubmitRegistration();
}

void GoBackSign::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void GoBackSign::Draw()
{
	DrawUI();
}

void GoBackSign::DrawUI()
{
	p_textDisplay->Render();

	DrawChildren();
}