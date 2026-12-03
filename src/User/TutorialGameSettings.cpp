#include "TutorialGameSettings.h"

#include "Ketchup.h"

#include "StageScene.h"
#include "DemoScene.h"
#include "CustomizeTankScene.h"
#include "SceneManager.h"
#include "TankSpec.h"

#include "ShaderManager.h"
#include "TextureManager.h"
#include "ImageManager.h"
#include "ModelManager.h"
#include "FontManager.h"

void TutorialGameSettings::LoadResources() {
	//---------------------------------------------------------------------------------------------------------
	// Load the Models
	//---------------------------------------------------------------------------------------------------------

	ModelManager::Load("axis", "Models/Axis.azul");
	ModelManager::Load("plane", "Models/Plane.azul");

	//---------------------------------------------------------------------------------------------------------
	// Load the Textures
	//---------------------------------------------------------------------------------------------------------

	TextureManager::Load("grid", "Textures/grid.tga");

	//---------------------------------------------------------------------------------------------------------
	// Create Images
	//---------------------------------------------------------------------------------------------------------

	//---------------------------------------------------------------------------------------------------------
	// Create SpriteFonts
	//---------------------------------------------------------------------------------------------------------

	//---------------------------------------------------------------------------------------------------------
	// Load the Shaders
	//---------------------------------------------------------------------------------------------------------

	ShaderManager::Load("textureFlat", "textureFlatRender");
	ShaderManager::Load("colorNoTexture", "colorNoTextureRender");
	

	// Set Start Scene
	SceneManager::SetStartScene(new DemoScene());
}

void TutorialGameSettings::InitGame() {
	// Ketchup Window Device setup
	SetWindowName("Ketchup Engine Demo");
	SetWidthHeight(1280, 720);
	SetVsync(0);
	SetClearColor(0.4f, 0.4f, 0.8f, 1.0f);

	TankTypes::BuildDB();
}

void TutorialGameSettings::EndGame() {

}