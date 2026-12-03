#ifndef SCENEAttorney_H
#define SCENEAttorney_H

#include "InputKey.h"
#include "Scene.h"
#include "SceneManager.h"

class CollisionManager;

class SceneAttorney
{
public:

	class InitEnd
	{
		friend class SceneManager;
		static void Init(Scene* s) { s->Init(); };
		static void End(Scene* s) { s->End(); };
	};

	class UpdateDraw
	{
		friend class DefaultSceneUpdate;
		friend class SwapSceneUpdate;
		friend class SceneManager;

		static void Update(Scene* s) { s->Update(); };
		static void Draw(Scene* s) { s->Draw(); };
	};

	class RegCmd
	{
		friend class Updatable;
		friend class Drawable;
		friend class Inputable;
		friend class Collidable;
		friend class Alarm;
		friend class GameObject;

		static void SubmitCommand(Scene* s, SceneRegistrationCommand* cmd) { s->SubmitCommand(cmd); };
	};

	class UpdateReg
	{
		friend class Updatable;

		static void Register(Scene* scene, Updatable* up) { scene->Register(up); };
		static void Deregister(Scene* scene, Updatable* up) { scene->Deregister(up); };
	};

	class DrawReg
	{
		friend class Drawable;

		static void Register(Scene* scene, Drawable* dr) { scene->Register(dr); };
		static void Deregister(Scene* scene, Drawable* dr) { scene->Deregister(dr); };
	};

	class InputReg
	{
		friend class Inputable;

		static void Register(Scene* scene, Inputable* in, InputKey k, KeyEvent ev) { scene->Register(in, k, ev); };
		static void Deregister(Scene* scene, Inputable* in, InputKey k, KeyEvent ev) { scene->Deregister(in, k, ev); };
	};

	class AlarmReg
	{
		friend class Alarm;

		static float Register(Scene* scene, Alarm* al, float sec) { return scene->Register(al, sec); };
		static void Deregister(Scene* scene, Alarm* al) { scene->Deregister(al); };
	};

	class CollisionReg
	{
		friend class Collidable;

		static void Register(Scene* scene, Collidable* co) { scene->Register(co); };
		static void Deregister(Scene* scene, Collidable* co) { scene->Deregister(co); };
		static CollisionManager* GetCollisionManager() { return &SceneManager::GetCurrentScene()->CollisionMgr; };
	};

};

#endif
