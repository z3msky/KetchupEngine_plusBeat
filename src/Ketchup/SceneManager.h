#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

class Scene;
class SceneUpdateStrategy;
class DefaultSceneUpdate;
class SwapSceneUpdate;

class SceneManager
{
public:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the start Scene. Should be set by the user in Ketchup::LoadResources. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="start">	The Scene to start the game in. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void SetStartScene(Scene* start);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets the next Scene. SceneManager will switch to the next scene at the top of the next frame. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="start">	The Scene to switch to. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void SetNextScene(Scene* scene);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets a pointer to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	A pointer to the active Scene. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static Scene* GetCurrentScene();

private:

	static SceneManager* Instance();
	static void Free();

	SceneManager();
	SceneManager(const SceneManager&) = delete;
	SceneManager& operator = (const SceneManager&) = delete;
	~SceneManager();

	Scene* p_currScene;
	Scene* p_nextScene;

	SceneUpdateStrategy* p_updateStrategy;
	DefaultSceneUpdate* p_defaultUpdate;
	SwapSceneUpdate* p_swapUpdate;

	static SceneManager* p_instance;

	// attorney access
	friend class SceneManagerAttorney;
	static void UpdateCurrentScene();
	static void DrawCurrentScene();
	static void SwapScene();


};

#endif