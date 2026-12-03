#include "TankCustomizer.h"

#include <Mouse.h>
#include <Mouse.h>
#include <VectApp.h>

#include "Ketchup.h"
#include "KMath.h"
#include "ImageManager.h"
#include "FontManager.h"

#include "KSprite.h"
#include "SpriteString.h"
#include "TankSpec.h"

TankCustomizer::TankCustomizer(Tank* tank)
	: p_tank(tank)
{

	p_tank->SetSpec(TankTypes::GetSpec(0));
	m_specIndex = 0;

	p_frameDefault = new KSprite(ImageManager::Get("framebg"));
	p_frameDefault->SetPixScale(250, 165);
	p_frameDefault->SetPivot(0, 0);
	p_frameDefault->SetPos(640, 360);

	p_specText = new SpriteString("spec str", FontManager::Get("Myanmar60"));
	p_specText->SetRelScale(0.5f, 0.5f);
	p_specText->SetPos(645, 360);

	UpdateStats();

	SubmitSceneEntry();
}

TankCustomizer::~TankCustomizer()
{
	delete p_frameDefault;
	delete p_specText;
}

void TankCustomizer::UpdateStats()
{
	std::string specString = GenerateSpecString(p_tank->GetSpec());
	p_specText->SetText(specString);
}

std::string TankCustomizer::GenerateSpecString(const TankSpec& spec)
{
	std::string out;

	out += spec.name + "\n";
	out += "Max Speed: " + std::to_string(spec.max_velocity).substr(0, 3) + "\n";
	out += "Acceleration: " + std::to_string(spec.acceleration).substr(0, 3) + "\n";
	out += "Weight: " + std::to_string(spec.weight).substr(0, 3) + "\n";
	out += "Pivot Speed: " + std::to_string(spec.rot_ang).substr(0, 3) + "\n";

	return out;
}

void TankCustomizer::UpdatePos()
{
	p_frameDefault->SetPos(m_x, m_y);
	p_specText->SetPos(m_x + 5, m_y);
}

void TankCustomizer::UpdateScale()
{
}

void TankCustomizer::EnterScene()
{
	Drawable::SubmitRegistration();
}

void TankCustomizer::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void TankCustomizer::Draw2D()
{
	p_frameDefault->Render();
	p_specText->Render();
}