#include "MusicGameSettings.h"

#include "Ketchup.h"
#include "SongSelectScene.h"

#include "SceneManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ImageManager.h"
#include "ModelManager.h"
#include "FontManager.h"

void MusicGameSettings::LoadResources() {
	//---------------------------------------------------------------------------------------------------------
	// Load the Models
	//---------------------------------------------------------------------------------------------------------

	ModelManager::Load("lane", "Models/lane.azul");
	ModelManager::Load("note", "Models/note.azul");
	ModelManager::Load("judge", "Models/judge.azul");
	ModelManager::Load("connector", "Models/connector.azul");



	//---------------------------------------------------------------------------------------------------------
	// Load the Textures
	//---------------------------------------------------------------------------------------------------------

	TextureManager::Load("grid", "Textures/grid.tga");
	TextureManager::Load("skybox", "Textures/space_sb.tga");
	TextureManager::Load("lane", 100, 100, 100);
	TextureManager::Load("pressnote", "Textures/down.tga");
	TextureManager::Load("relnote", "Textures/up.tga");
	TextureManager::Load("connector", 255, 0, 0);
	TextureManager::Load("judge", 255, 0, 255);
	TextureManager::Load("framebg", "Textures/framebg.tga");
	TextureManager::Load("framebg40", "Textures/framebg40.tga");
	TextureManager::Load("framebg60", "Textures/framebg60.tga");
	TextureManager::Load("framebg80", "Textures/framebg80.tga");
	TextureManager::Load("framebg100", "Textures/framebg100.tga");
	TextureManager::Load("logo", "Textures/logo.tga");

	//---------------------------------------------------------------------------------------------------------
	// Create Images
	//---------------------------------------------------------------------------------------------------------

	ImageManager::Load("framebg", TextureManager::Get("framebg"));
	ImageManager::Load("framebg40", TextureManager::Get("framebg40"));
	ImageManager::Load("framebg60", TextureManager::Get("framebg60"));
	ImageManager::Load("framebg80", TextureManager::Get("framebg80"));
	ImageManager::Load("framebg100", TextureManager::Get("framebg100"));
	ImageManager::Load("logo", TextureManager::Get("logo"));

	//---------------------------------------------------------------------------------------------------------
	// Create SpriteFonts
	//---------------------------------------------------------------------------------------------------------

	FontManager::Load("Myanmar30", "Myanmar30");

	//---------------------------------------------------------------------------------------------------------
	// Load the Shaders
	//---------------------------------------------------------------------------------------------------------

	ShaderManager::Load("textureFlat", "textureFlatRender");
	ShaderManager::Load("colorNoTexture", "colorNoTextureRender");
	

	// Set Start Scene
	//SceneManager::SetStartScene(new MusicScene("Ke$ha - TiK ToK"));
	SceneManager::SetStartScene(new SongSelectScene());
}

void MusicGameSettings::InitGame() {
	// Ketchup Window Device setup
	SetWindowName("Ketchup Engine Demo");
	SetWidthHeight(1280, 720);
	SetVsync(0);
	SetClearColor(0.4f, 0.4f, 0.8f, 1.0f);

}

void MusicGameSettings::EndGame() {

}