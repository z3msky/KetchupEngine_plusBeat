#ifndef SCENEMANAGERATTORNEY_H
#define SCENEMANAGERATTORNEY_H

#include "SceneManager.h"

class SceneManagerAttorney
{
public:
	
	class UpdateDraw
	{
		friend class Ketchup;
		static void UpdateCurrentScene() { SceneManager::UpdateCurrentScene(); };
		static void DrawCurrentScene() { SceneManager::DrawCurrentScene(); };
	};

	class Swap
	{
		friend class SwapSceneUpdate;
		static void SwapScene() { SceneManager::SwapScene(); };
	};

	class Memory
	{
		friend class Ketchup;
		static void Free() { SceneManager::Free(); };
	};

};

#endif
