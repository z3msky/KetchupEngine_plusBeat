#ifndef SCENE_H
#define SCENE_H

#include "RegistrationBroker.h"
#include "UpdatableManager.h"
#include "DrawableManager.h"
#include "AlarmManager.h"
#include "InputableManager.h"
#include "CollisionManager.h"
#include "CameraManager.h"
#include "SceneTerrainManager.h"

class Ketchup;
class Collidable;


enum class KeyEvent;
class UICanvas;

class Scene {
public:

	Scene();
	Scene(const Scene&) = delete;
	Scene& operator = (const Scene&) = delete;
	virtual ~Scene();



	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Passthrough for this Scene's CameraManager's CameraManager::GetMainCam(). </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	A pointer to the Scene's main perspective camera. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Camera* GetMainCam();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Passthrough for this Scene's CameraManager's CameraManager::GetUICam(). </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	A pointer to the Scene's orthographic UI camera. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Camera* GetUICam();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the scene's active Terrain. </summary>
	///
	/// <remarks>	Haru, 5/10/2023. </remarks>
	///
	/// <param name="mapKey"> MapKey for the desired Terrain. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SetTerrain(std::string mapKey);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Passthrough for this Scene's SceneTerrainManager's SceneTerrainManager::GetCurrentTerrain(). </summary>
	///
	/// <remarks>	Haru, 5/10/2023. </remarks>
	///
	/// <returns>	A pointer to the Scene's current Terrain. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Terrain* GetTerrain();

	UICanvas* GetCanvas();

protected:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets collision pair to be tested in the scene. To be called by user in Init(). </summary>
	///
	/// <typeparam name="C1">	Type of the first CollisionGroup. </typeparam>
	/// <typeparam name="C2">	Type of the Second CollisionGroup. </typeparam>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	template<typename C1, typename C2>
	void SetCollisionPair()
	{
		CollisionMgr.SetCollisionPair<C1, C2>();
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets self collision to be tested for a CollisionGroup in the scene. To be called by user in Init(). </summary>
	///
	/// <typeparam name="C1">	Type of the CollisionGroup to self-test. </typeparam>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	template<typename C1>
	void SetCollisionSelf()
	{
		CollisionMgr.SetCollisionSelf<C1>();
	}

	template<typename C1>
	void SetCollisionTerrain()
	{
		CollisionMgr.SetCollisionTerrain<C1>();
	}
	
private:

	RegistrationBroker RegBroker;

	UpdatableManager UpdateMgr;
	DrawableManager DrawMgr;
	AlarmManager AlarmMgr;
	InputableManager InputMgr;
	CollisionManager CollisionMgr;

	CameraManager CameraMgr;
	SceneTerrainManager TerrainMgr;
	UICanvas* p_canvas;


	// Attorney Access
	friend class SceneAttorney;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Initializes this scene. Called by the SceneManager when setting up the Scene. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Init() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Ends this scene. Called by the SceneManager when cleaning up the Scene. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void End() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Excecuted at top of frame, after registration commands are processed, but before any
	/// 			Alarm, Inputable, or GameObject are updated. Does nothing by default. To be optionally
	/// 			overridden by user. </summary>
	///
	/// <remarks>	Haru, 3/27/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void TopOfFrame() {};

	void Update();
	void Draw();

	void SubmitCommand(SceneRegistrationCommand* c);

	void Register(Updatable* up);
	void Deregister(Updatable* up);

	void Register(Drawable* dr);
	void Deregister(Drawable* dr);

	float Register(Alarm* al, float sec);
	void Deregister(Alarm* al);

	void Register(Inputable* in, InputKey k, KeyEvent ev);
	void Deregister(Inputable* in, InputKey k, KeyEvent ev);

	void Register(Collidable* co);
	void Deregister(Collidable* co);

};

#endif
