#include "PostObstacle.h"

#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"

void PostObstacle::SetupGObj()
{
	// create graphics object
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	pGObj_Obstacle = new GraphicsObject_TextureLight(
		ModelManager::Get("post"),
		ShaderManager::Get("textureLight"),
		TextureManager::Get("post"),
		LightColor,
		LightPos);
}