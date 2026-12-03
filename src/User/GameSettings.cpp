#include "GameSettings.h"

#include "Ketchup.h"

#include "TitleScene.h"
#include "StageScene.h"

#include "SceneManager.h"
#include "TerrainManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ImageManager.h"
#include "ModelManager.h"
#include "FontManager.h"
#include "TankSpec.h"

void GameSettings::LoadResources() {
	//---------------------------------------------------------------------------------------------------------
	// Load the Models
	//---------------------------------------------------------------------------------------------------------

	// Beat
	ModelManager::Load("lane", "Models/lane.azul");
	ModelManager::Load("note", "Models/note.azul");
	ModelManager::Load("judge", "Models/judge.azul");
	ModelManager::Load("connector", "Models/connector.azul");

	// Tank
	ModelManager::Load("tank", "Models/tank2.azul");
	ModelManager::Load("bullet", "Models/bullet.azul");
	ModelManager::Load("rocket", "Models/rocket.azul");
	ModelManager::Load("post", "Models/post.azul");

	//---------------------------------------------------------------------------------------------------------
	// Load the Textures
	//---------------------------------------------------------------------------------------------------------

	TextureManager::Load("lane", 100, 100, 100);
	TextureManager::Load("pressnote", "Textures/down.tga");
	TextureManager::Load("relnote", "Textures/up.tga");
	TextureManager::Load("connector", 255, 0, 0);
	TextureManager::Load("judge", 255, 0, 255);

	TextureManager::Load("skybox", "Textures/space_sb.tga");
	TextureManager::Load("terrain", 100, 255, 100);
	TextureManager::Load("post", 100, 100, 100);
	TextureManager::Load("wall", 100, 100, 255);

	TextureManager::Load("tank", "Textures/tank_purple.tga");
	TextureManager::Load("tank-yellow", "Textures/tank_yellow.tga");
	
	TextureManager::Load("bullet", 255, 0, 0);
	TextureManager::Load("rocket", "Textures/rocket.tga");

	TextureManager::Load("beatlogo", "Textures/beatlogo.tga");
	TextureManager::Load("tanklogo", "Textures/tanklogo.tga");
	TextureManager::Load("framebg", "Textures/framebg.tga");
	TextureManager::Load("framebg40", "Textures/framebg40.tga");
	TextureManager::Load("framebg60", "Textures/framebg60.tga");
	TextureManager::Load("framebg80", "Textures/framebg80.tga");
	TextureManager::Load("framebg100", "Textures/framebg100.tga");
	TextureManager::Load("reticle", "Textures/reticle.tga");
	TextureManager::Load("redgauge", "Textures/redgauge.tga");
	TextureManager::Load("greengauge", "Textures/greengauge.tga");
	TextureManager::Load("yellowgauge", "Textures/yellowgauge.tga");
	
	TextureManager::Load("iris", 93, 63, 211);
	TextureManager::Load("red", 255, 0, 0);
	TextureManager::Load("white", 255, 255, 255);

	//---------------------------------------------------------------------------------------------------------
	// Create Images
	//---------------------------------------------------------------------------------------------------------

	ImageManager::Load("beatlogo", TextureManager::Get("beatlogo"));
	ImageManager::Load("tanklogo", TextureManager::Get("tanklogo"));
	ImageManager::Load("reticle", TextureManager::Get("reticle"));
	ImageManager::Load("greengauge", TextureManager::Get("greengauge"));
	ImageManager::Load("redgauge", TextureManager::Get("redgauge"));
	ImageManager::Load("yellowgauge", TextureManager::Get("yellowgauge"));
	ImageManager::Load("framebg", TextureManager::Get("framebg"));
	ImageManager::Load("framebg40", TextureManager::Get("framebg40"));
	ImageManager::Load("framebg60", TextureManager::Get("framebg60"));
	ImageManager::Load("framebg80", TextureManager::Get("framebg80"));
	ImageManager::Load("framebg100", TextureManager::Get("framebg100"));

	//---------------------------------------------------------------------------------------------------------
	// Create SpriteFonts
	//---------------------------------------------------------------------------------------------------------
	FontManager::Load("Myanmar10", "Myanmar10");
	FontManager::Load("Myanmar20", "Myanmar20");
	FontManager::Load("Myanmar30", "Myanmar30");
	FontManager::Load("Myanmar60", "Myanmar60");

	//---------------------------------------------------------------------------------------------------------
	// Create Terrain
	//---------------------------------------------------------------------------------------------------------

	TerrainManager::Load("mainterrain", "hmsmall.tga", TextureManager::Get("terrain"), 60, 8, -5.5f, 10, 10);

	//---------------------------------------------------------------------------------------------------------
	// Load the Shaders
	//---------------------------------------------------------------------------------------------------------

	ShaderManager::Load("textureFlat", "textureFlatRender");
	ShaderManager::Load("colorNoTexture", "colorNoTextureRender");
	

	// Set Start Scene
	SceneManager::SetStartScene(new TitleScene());
	//SceneManager::SetStartScene(new StageScene());
}

void GameSettings::InitGame() {
	// Ketchup Window Device setup
	SetWindowName("Ketchup Engine Demo");
	SetWidthHeight(1280, 720);
	SetVsync(0);
	SetClearColor(0.4f, 0.4f, 0.8f, 1.0f);

	TankTypes::BuildDB();
}

void GameSettings::EndGame() {

}