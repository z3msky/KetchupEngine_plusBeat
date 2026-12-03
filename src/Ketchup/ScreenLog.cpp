#include "ScreenLog.h"

#include "SpriteString.h"
#include "FontManager.h"

ScreenLog* ScreenLog::p_instance;
char ScreenLog::debugBuf[256];

ScreenLog::ScreenLog()
	: m_text("")
{
	p_textDisplay = new SpriteString("Setup text", FontManager::Get("Myanmar20"));
	p_textDisplay->SetPos(0, 0);
}

ScreenLog::~ScreenLog()
{
	delete p_textDisplay;
}

ScreenLog* ScreenLog::Instance()
{
	if (!p_instance) p_instance = new ScreenLog();
	return p_instance;
}

void ScreenLog::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void ScreenLog::Clear()
{
	ScreenLog* ins = Instance();
	ins->m_text = "";
}

void ScreenLog::Write(const char* message, ...)
{
	va_list args;

	va_start(args, message);
	vsprintf_s(debugBuf, message, args);
	va_end(args);


	ScreenLog* ins = Instance();
	ins->m_text += std::string(debugBuf);
}

void ScreenLog::ConnectToScene()
{
	Instance()->SubmitSceneEntry();
}

void ScreenLog::DisconnectFromScene()
{
	Instance()->SubmitSceneExit();
}

void ScreenLog::EnterScene()
{
	Drawable::SubmitRegistration();
}

void ScreenLog::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void ScreenLog::UpdateTextDisplay()
{
	ScreenLog* ins = Instance();
	ins->p_textDisplay->SetText(ins->m_text);
}

void ScreenLog::Draw2D()
{
	p_textDisplay->Render();
}