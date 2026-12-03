#include "WorldPlane.h"

#include "SceneManager.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"

WorldPlane::WorldPlane()
{
	//create graphics objects
	pGObj_Plane = new GraphicsObject_TextureFlat(
		ModelManager::Get("plane"),
		ShaderManager::Get("textureFlat"),
		TextureManager::Get("grid"));

	pGObj_Axis = new GraphicsObject_ColorNoTexture(
		ModelManager::Get("axis"),
		ShaderManager::Get("colorNoTexture"));


	// create matrices for in-world placement
	Matrix world;

	world = Matrix(IDENTITY);
	pGObj_Axis->SetWorld(world);
	world = Matrix(SCALE, 400, 400, 400);
	pGObj_Plane->SetWorld(world);

}

WorldPlane::~WorldPlane()
{
	delete pGObj_Plane;
	delete pGObj_Axis;
}

void WorldPlane::EnterScene()
{
	Drawable::SubmitRegistration();
}

void WorldPlane::ExitScene()
{
	Drawable::SubmitDeregistration();
}

void WorldPlane::Draw()
{
	pGObj_Plane->Render(SceneManager::GetCurrentScene()->GetMainCam());
	pGObj_Axis->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

