#include "Gauge.h"

#include "Scene.h"
#include "SceneManager.h"
#include "TimeManager.h"
#include "ImageManager.h"
#include "FontManager.h"
#include "KSprite.h"
#include "SpriteString.h"
#include "KMath.h"


Gauge::Gauge()
{
	m_val = 100;
	m_flairVal = 100;
	m_modMax = 100;

	p_frameDefault = new KSprite(ImageManager::Get("framebg"));
	p_frameDefault->SetPivot(0, 50);

	p_flairBar = new KSprite(ImageManager::Get("redgauge"));
	p_flairBar->SetPivot(0, 50);

	p_trueBar = new KSprite(ImageManager::Get("greengauge"));
	p_trueBar->SetPivot(0, 50);

	p_readOut = new SpriteString("*/*", FontManager::Get("Myanmar60"));
}

Gauge::~Gauge()
{
	delete p_frameDefault;
	delete p_flairBar;
	delete p_trueBar;
	delete p_readOut;
}

void Gauge::SetValue(int val, int max)
{
	if (max != m_modMax)
	{
		float flairPercent = m_flairVal / m_modMax;
		m_flairVal = flairPercent * max;
		p_flairBar->SetPixWidth(m_w * flairPercent);
	}

	m_val = (float)val;
	m_modMax = (float)max;
	p_trueBar->SetPixWidth(m_w * (m_val / m_modMax));

	std::string readStr = std::to_string((int)m_val) + "/" + std::to_string((int)m_modMax);
	p_readOut->SetText(readStr);
}

void Gauge::UpdatePos()
{
	p_frameDefault->SetPos(m_x, m_y);
	p_flairBar->SetPos(m_x, m_y);
	p_trueBar->SetPos(m_x, m_y);
	p_readOut->SetPos(m_x + p_frameDefault->GetWidth() * 1.05f, m_y - p_frameDefault->GetHeight()/4);
}

void Gauge::UpdateScale()
{
	p_frameDefault->SetPixScale(m_w, m_h);
	p_flairBar->SetPixScale(m_w * (m_flairVal / m_modMax), m_h * 0.6f);
	p_trueBar->SetPixScale(m_w * (m_val / m_modMax), m_h * 0.8f);
	p_readOut->SetPos(m_x + p_frameDefault->GetWidth() * 1.05f, m_y - p_frameDefault->GetHeight() / 4);
}

void Gauge::EnterScene()
{
	Updatable::SubmitRegistration();
	Show();
}

void Gauge::ExitScene()
{
	Updatable::SubmitDeregistration();
	Hide();
}

void Gauge::Update()
{
	float t = m_flairSpeed * TimeManager::GetFrameTime();
	if (t > 1) t = 1;

	m_flairVal = KMath::Lerp(m_flairVal, m_val, t);

	p_flairBar->SetPixWidth(m_w * (m_flairVal / m_modMax));

}

void Gauge::Draw2D()
{
	p_frameDefault->Render();
	p_flairBar->Render();
	p_trueBar->Render();
	p_readOut->Render();
}
